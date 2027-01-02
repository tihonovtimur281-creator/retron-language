#include "transpile.h"
#include "../helpers/expression_parser.h"

static void transpile_block_code(Token tokens[], int start_index, int end_index, char *output_block_c_code, char *curr_cls, int token_count);

static const char *type_convert(const char *retron_type)
{
    if (strcmp(retron_type, "string") == 0)
    {
        return "char*";
    }
    else if (strcmp(retron_type, "long") == 0)
    {
        return "long long";
    }
    else
    {
        return retron_type;
    }
}
static const char *datatype_to_c_str(DataType dt, const char *custom_name)
{
    switch (dt)
    {
    case TYPE_CHAR:
        return "char";
    case TYPE_SHORT:
        return "short";
    case TYPE_INT:
        return "int";
    case TYPE_LONG:
        return "long long";
    case TYPE_FLOAT:
        return "float";
    case TYPE_DOUBLE:
        return "double";
    case TYPE_BOOL:
        return "bool";
    case TYPE_STRING:
        return "char*";
    case TYPE_CUSTOM:
        return custom_name;
    default:
        return "void";
    }
}

void transpile(Token tokens[], int token_count, char output_string[MAX_OUTPUT_STRING])
{
    Token current_token;

    char *headers = "#include <stdio.h>\n#include <locale.h>\n#include <stdlib.h>\n#include <string.h>\n#include <ctype.h>\n#include <math.h>\n#include <stdbool.h>\n\n\n";
    snprintf(output_string, MAX_OUTPUT_STRING, headers);

    // stdfunctions
    char *string_stdfunction_sum_string = "char* stdRetron_sum_strings(char* str1, char* str2)\n{\n\tchar* return_str = (char*)malloc(strlen(str1) + strlen(str2) + 1);\n\tsnprintf(return_str, strlen(str1) + strlen(str2) + 1, \"%%s%%s\", str1, str2);\n\treturn return_str;\n}\n\n\n";
    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "%s", string_stdfunction_sum_string);

    char *string_print_stdfunction = "#define GET_FORMAT(x) _Generic((x), \\\n\tbool:               \"%%d\",   \\\n\tchar:               \"%%c\",   \\\n\tshort:              \"%%hd\",  \\\n\tint:                \"%%d\",   \\\n\tlong long:          \"%%lld\", \\\n\tfloat:              \"%%f\",   \\\n\tdouble:             \"%%f\",   \\\n\tchar *:             \"%%s\",   \\\n\tconst char *:       \"%%s\",   \\\n\tdefault:            \"%%p\"    \\\n)\n\n#define stdRetron_print(x) printf(GET_FORMAT(x), (x))\n\n\n";
    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "%s", string_print_stdfunction);

    char *array_helper = "void* stdRetron_arr_set_size(void *ptr, int needed_idx, size_t elem_size)\n{\n\tsize_t *raw = ptr ? ((size_t*)ptr - 1) : NULL;\n\tsize_t cur_len = raw ? raw[0] : 0;\n\tif ((size_t)needed_idx >= cur_len)\n\t{\n\t\tsize_t new_len = needed_idx + 1;\n\t\traw = (size_t*)realloc(raw, sizeof(size_t) + elem_size * new_len);\n\t\traw[0] = new_len;\n\t\tvoid *data = (void*)(raw + 1);\n\t\tmemset((char*)data + cur_len * elem_size, 0, (new_len - cur_len) * elem_size);\n\t\treturn data;\n\t}\n\treturn ptr;\n}\n\n\n";
    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "%s", array_helper);

    // classes
    for (int i = 0; i < token_count; i++)
    {
        current_token = tokens[i];

        int start_body_class = -1;

        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "class") == 0)
        {
            current_token = tokens[++i];
            Token name_class_token = current_token;
            snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "typedef struct %s {\n", name_class_token.value);

            i++;
            current_token = tokens[i];

            start_body_class = i;

            int end_index = where_figure_bracket_end(tokens, token_count, i);
            while (i < end_index)
            {
                // field
                if (current_token.type == TOKEN_TYPE || (current_token.type == TOKEN_IDENTIFIER && tokens[i + 1].type == TOKEN_IDENTIFIER))
                {
                    int tmp = i;

                    int dims = 0;
                    i += 3;
                    current_token = tokens[i];
                    while (strcmp(current_token.value, "]") == 0)
                    {
                        dims++;
                        i += 2;
                        current_token = tokens[i];
                    }
                    char square_brackets[256] = "";
                    if (dims != 0)
                    {
                        for (int i = 0; i < dims; i++)
                        {
                            snprintf(square_brackets + strlen(square_brackets), 256 - strlen(square_brackets), "*");
                        }
                    }

                    i = tmp;
                    current_token = tokens[i];

                    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\t%s%s %s;\n", type_convert(current_token.value), square_brackets, tokens[i + 1].value);
                    i++;
                }
                // method
                else if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "fun") == 0)
                {
                    i += 2;
                    current_token = tokens[i];

                    int index_return_type = i;

                    int return_dims = 0;
                    while (i + 2 < token_count && tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "[") == 0 && tokens[i + 2].type == TOKEN_BRACKET && strcmp(tokens[i + 2].value, "]") == 0)
                    {
                        i += 2;
                        return_dims++;
                    }
                    current_token = tokens[i];

                    i++;
                    int index_name_method = i;

                    i++;
                    current_token = tokens[i];

                    char params[4096] = "";
                    int end_params = where_round_bracket_end(tokens, token_count, i);
                    i++;
                    current_token = tokens[i];
                    while (i < end_params)
                    {
                        snprintf(params + strlen(params), 4096 - strlen(params), "%s ", current_token.value);
                        i++;
                        current_token = tokens[i];
                    }
                    i = end_params;

                    if (return_dims == 0)
                    {
                        if (strcmp(tokens[index_name_method].value, "constructor") != 0)
                        {
                            if (strlen(params) != 0)
                            {
                                snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\t%s (*%s)(struct %s *this, %s);\n", tokens[index_return_type].value, tokens[index_name_method].value, name_class_token.value, params);
                            }
                            else
                            {
                                snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\t%s (*%s)(struct %s *this);\n", tokens[index_return_type].value, tokens[index_name_method].value, name_class_token.value);
                            }
                        }
                    }
                    else
                    {
                        // возвращение многомерного массива
                        if (strcmp(tokens[index_name_method].value, "constructor") != 0)
                        {
                            char *zvezdocki = (char *)calloc(return_dims + 1, sizeof(char));
                            for (int j = 0; j < return_dims; j++)
                            {
                                zvezdocki[j] = '*';
                            }
                            if (strlen(params) != 0)
                            {
                                snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\t%s%s (*%s)(struct %s *this, %s);\n", tokens[index_return_type].value, zvezdocki, tokens[index_name_method].value, name_class_token.value, params);
                            }
                            else
                            {
                                snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\t%s%s (*%s)(struct %s *this);\n", tokens[index_return_type].value, zvezdocki, tokens[index_name_method].value, name_class_token.value);
                            }
                            free(zvezdocki);
                        }
                    }
                    i++;
                    i = where_figure_bracket_end(tokens, token_count, i);
                }
                i++;
                current_token = tokens[i];
            }
            snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "} %s;\n", name_class_token.value);
            // realisation method returned array and no
            i = start_body_class;
            // realisation constructor
            i = start_body_class;
        }
    }
    // function возвращающие массив и нет
    // main
    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "int main(int argc, char const *argv[])\n{\n");
    // code
    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\tsetlocale(LC_ALL, \".UTF-8\");\n\n");
    transpile_block_code(tokens, 0, token_count, output_string + strlen(output_string), NULL, token_count);
    // }
    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\treturn 0;\n}\n");
}
// snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "");

// функция для компиляции блока кода
static void transpile_block_code(Token tokens[], int start_index, int end_index, char *output_block_c_code, char *curr_cls, int token_count)
{
    Token current_token;
    if ((start_index == end_index) || (start_index == end_index - 1))
        return;

    // start_index включительно, end_index не включительно
    for (int i = start_index; i < end_index; i++)
    {
        current_token = tokens[i];

        if (current_token.type == TOKEN_KEYWORD && (strcmp(current_token.value, "class") == 0 || strcmp(current_token.value, "fun") == 0))
        {
            symbol_table_step_into_next_child(&symbol_table);
            symbol_table_exit_scope(&symbol_table);

            // Идем вперед до открывающей фигурной скобки тела класса или функции
            while (i < end_index && !(tokens[i].type == TOKEN_BRACKET && strcmp(tokens[i].value, "{") == 0))
            {
                i++;
            }

            // Перепрыгиваем на закрывающую скобку '}' (в конце итерации for сделает i++)
            int block_end = where_figure_bracket_end(tokens, end_index, i);
            if (block_end != -1)
            {
                i = block_end;
            }
            continue;
        }
        // объявления с инициализацией и без обычных переменных/массивы
        if (current_token.type == TOKEN_TYPE)
        {
            // arrays
            if (tokens[i + 2].type == TOKEN_BRACKET && strcmp(tokens[i + 2].value, "[") == 0)
            {
                bool is_init = false;

                int tmp = i;
                while (!(tokens[tmp].type == TOKEN_SYMBOLS && strcmp(tokens[tmp].value, ";") == 0))
                {
                    if (tokens[tmp].type == TOKEN_OPERATOR && strcmp(tokens[tmp].value, "=") == 0)
                    {
                        is_init = true;
                    }
                    tmp++;
                }

                if (is_init)
                {
                    const char *type_array = type_convert(tokens[i].value);
                    const char *name_array = tokens[i + 1].value;

                    int dims = 0;
                    i = i + 2;
                    current_token = tokens[i];

                    while (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "[") == 0 && tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "]") == 0)
                    {
                        dims++;
                        i += 2;
                        current_token = tokens[i];
                    }

                    char *zvezdochki = (char *)calloc(dims + 1, sizeof(char));
                    for (int j = 0; j < dims; j++)
                    {
                        zvezdochki[j] = '*';
                    }

                    int rhs_start = i + 1; // пропускаем '='
                    if (tokens[rhs_start].type == TOKEN_BRACKET && strcmp(tokens[rhs_start].value, "[") == 0)
                    {
                        snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s%s %s;\n", type_array, zvezdochki, name_array);

                        int close_br = where_square_bracket_end(tokens, tmp, rhs_start);
                        transpile_array_init(tokens, rhs_start, close_br, name_array, type_array, dims, curr_cls, output_block_c_code);
                    }
                    else
                    {
                        char rhs_c[4096];
                        transpile_expression(tokens, rhs_start, tmp, rhs_c, sizeof(rhs_c), curr_cls);
                        snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s%s %s = %s;\n", type_array, zvezdochki, name_array, rhs_c);
                    }

                    free(zvezdochki);

                    i = tmp;
                    current_token = tokens[i];
                    continue;
                }
                else
                {
                    const char *type_array = type_convert(tokens[i].value);
                    const char *name_array = tokens[i + 1].value;

                    int dims = 0;
                    i = i + 3;
                    current_token = tokens[i];

                    while (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "]") == 0)
                    {
                        dims++;
                        i += 2;
                        current_token = tokens[i];
                    }
                    char *zvezdochki = (char *)malloc(dims + 1);

                    for (int j = 0; j < dims; j++)
                    {
                        zvezdochki[j] = '*';
                    }
                    zvezdochki[dims] = '\0';

                    snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s%s %s = NULL;\n", type_array, zvezdochki, name_array);

                    free(zvezdochki);

                    i = tmp;
                    current_token = tokens[i];
                    continue;
                }
            }

            if (tokens[i + 2].type == TOKEN_SYMBOLS && strcmp(tokens[i + 2].value, ";") == 0)
            {
                // без инициализации
                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s %s%s\n", type_convert(current_token.value), tokens[i + 1].value, tokens[i + 2].value);
                i += 2;
                current_token = tokens[i];
                continue;
            }
            else
            {
                int start_expr = i + 3;
                int end_expr = start_expr;
                while (!(tokens[end_expr].type == TOKEN_SYMBOLS && strcmp(tokens[end_expr].value, ";") == 0))
                {
                    end_expr++;
                }

                char c_expr[8192];
                transpile_expression(tokens, start_expr, end_expr, c_expr, MAX_OUTPUT_STRING, curr_cls);

                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s %s = %s;\n", type_convert(current_token.value), tokens[i + 1].value, c_expr);

                i = end_expr;
                continue;
            }
        }
        // присваивание переменным, массивам, элементам массива, полям
        if ((current_token.type == TOKEN_IDENTIFIER || (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "this") == 0)) && !(current_token.type == TOKEN_IDENTIFIER && i + 1 < end_index && tokens[i + 1].type == TOKEN_IDENTIFIER))
        {
            int eq_pos = -1;
            int semi_pos = i;
            while (semi_pos < end_index && !(tokens[semi_pos].type == TOKEN_SYMBOLS && strcmp(tokens[semi_pos].value, ";") == 0))
            {
                if (eq_pos == -1 && tokens[semi_pos].type == TOKEN_OPERATOR && strcmp(tokens[semi_pos].value, "=") == 0)
                {
                    eq_pos = semi_pos;
                }
                semi_pos++;
            }

            if (eq_pos != -1)
            {
                int rhs_start = eq_pos + 1;

                // Определяем целевой символ (переменную или поле объекта obj.field / this.field) и позицию начала '['
                Symbol *target_sym = NULL;
                int bracket_start = i + 1;
                char target_c_name[1024] = "";

                if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "this") == 0 &&
                    i + 2 < eq_pos && strcmp(tokens[i + 1].value, ".") == 0)
                {
                    Symbol *cls_sym = curr_cls ? symbol_table_lookup(&symbol_table, curr_cls) : NULL;
                    target_sym = symbol_table_lookup_in_class(cls_sym, tokens[i + 2].value);
                    snprintf(target_c_name, sizeof(target_c_name), "this->%s", tokens[i + 2].value);
                    bracket_start = i + 3;
                }
                else if (current_token.type == TOKEN_IDENTIFIER)
                {
                    Symbol *base_sym = symbol_table_lookup(&symbol_table, current_token.value);
                    if (base_sym && base_sym->kind == KIND_VARIABLE && base_sym->details.var.type == TYPE_CUSTOM &&
                        i + 2 < eq_pos && strcmp(tokens[i + 1].value, ".") == 0)
                    {
                        Symbol *cls_sym = symbol_table_lookup(&symbol_table, base_sym->details.var.custom_type_name);
                        target_sym = symbol_table_lookup_in_class(cls_sym, tokens[i + 2].value);
                        snprintf(target_c_name, sizeof(target_c_name), "%s.%s", current_token.value, tokens[i + 2].value);
                        bracket_start = i + 3;
                    }
                    else
                    {
                        target_sym = base_sym;
                        snprintf(target_c_name, sizeof(target_c_name), "%s", current_token.value);
                        bracket_start = i + 1;
                    }
                }

                // СЛУЧАЙ 1: Присваивание массива целиком (arr = [...] или obj.arr = [[23, 6], [34, 5]])
                if (target_sym && target_sym->kind == KIND_VARIABLE && target_sym->details.var.is_array &&
                    bracket_start == eq_pos && tokens[rhs_start].type == TOKEN_BRACKET && strcmp(tokens[rhs_start].value, "[") == 0)
                {
                    const char *c_base = datatype_to_c_str(target_sym->details.var.type, target_sym->details.var.custom_type_name);
                    int close_br = where_square_bracket_end(tokens, semi_pos, rhs_start);
                    transpile_array_init(tokens, rhs_start, close_br, target_c_name, c_base, target_sym->details.var.array_dimension, curr_cls, output_block_c_code);

                    i = semi_pos;
                    continue;
                }

                // СЛУЧАЙ 2: Присваивание элементу массива по индексам (arr[0][1][2] = 5 или obj.arr[0][1] = 5)
                if (target_sym && target_sym->kind == KIND_VARIABLE && target_sym->details.var.is_array &&
                    bracket_start < eq_pos && tokens[bracket_start].type == TOKEN_BRACKET && strcmp(tokens[bracket_start].value, "[") == 0)
                {
                    const char *c_base = datatype_to_c_str(target_sym->details.var.type, target_sym->details.var.custom_type_name);
                    int total_dims = target_sym->details.var.array_dimension;

                    char prefix[1024];
                    snprintf(prefix, sizeof(prefix), "%s", target_c_name);

                    int cursor = bracket_start;
                    int level = 0;
                    while (cursor < eq_pos && tokens[cursor].type == TOKEN_BRACKET && strcmp(tokens[cursor].value, "[") == 0)
                    {
                        int close_sq = where_square_bracket_end(tokens, eq_pos, cursor);
                        char idx_expr[512];
                        transpile_expression(tokens, cursor + 1, close_sq, idx_expr, sizeof(idx_expr), curr_cls);

                        char ptr_stars[64] = "", elem_stars[64] = "";
                        for (int s = 0; s < total_dims - level; s++)
                            strcat(ptr_stars, "*");
                        for (int s = 0; s < total_dims - level - 1; s++)
                            strcat(elem_stars, "*");

                        snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s = (%s%s)stdRetron_arr_set_size(%s, %s, sizeof(%s%s));\n", prefix, c_base, ptr_stars, prefix, idx_expr, c_base, elem_stars);

                        snprintf(prefix + strlen(prefix), sizeof(prefix) - strlen(prefix), "[%s]", idx_expr);
                        level++;
                        cursor = close_sq + 1;
                    }

                    char rhs_c[4096];
                    transpile_expression(tokens, rhs_start, semi_pos, rhs_c, sizeof(rhs_c), curr_cls);
                    snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s = %s;\n", prefix, rhs_c);

                    i = semi_pos;
                    continue;
                }

                // СЛУЧАЙ 3: Обычное присваивание переменным, полям и индексам строк (x = 10;, p.age = 30;, obj.name[0] = 'f';)
                if (!(tokens[rhs_start].type == TOKEN_KEYWORD && strcmp(tokens[rhs_start].value, "new") == 0))
                {
                    char lhs_c[1024];
                    char rhs_c[4096];
                    transpile_expression(tokens, i, eq_pos, lhs_c, sizeof(lhs_c), curr_cls);
                    transpile_expression(tokens, rhs_start, semi_pos, rhs_c, sizeof(rhs_c), curr_cls);

                    snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s = %s;\n", lhs_c, rhs_c);

                    i = semi_pos;
                    continue;
                }
            }
        }
        // объявления объектов
        // echo
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "echo") == 0)
        {
            i++;
            int semi_index = i;
            while (!(tokens[semi_index].type == TOKEN_SYMBOLS && strcmp(tokens[semi_index].value, ";") == 0))
            {
                semi_index++;
            }

            while (i < semi_index)
            {
                int comma_index = i;
                int depth_round = 0;
                int depth_square = 0;

                // Ищем запятую только на верхнем уровне (вне скобок функций и массивов) или конец инструкции ';'
                while (comma_index < semi_index)
                {
                    if (tokens[comma_index].type == TOKEN_BRACKET)
                    {
                        if (strcmp(tokens[comma_index].value, "(") == 0)
                            depth_round++;
                        else if (strcmp(tokens[comma_index].value, ")") == 0)
                            depth_round--;
                        else if (strcmp(tokens[comma_index].value, "[") == 0)
                            depth_square++;
                        else if (strcmp(tokens[comma_index].value, "]") == 0)
                            depth_square--;
                    }
                    else if (depth_round == 0 && depth_square == 0 && tokens[comma_index].type == TOKEN_SYMBOLS && strcmp(tokens[comma_index].value, ",") == 0)
                    {
                        break;
                    }
                    comma_index++;
                }

                char echo_param[4096] = "";
                transpile_expression(tokens, i, comma_index, echo_param, sizeof(echo_param), curr_cls);

                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\tstdRetron_print(%s);\n", echo_param);

                i = comma_index + 1;
            }

            i = semi_index;
            continue;
        }
        // input
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "input") == 0)
        {
            i++;

            int semi_index = i + 1;

            snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\tscanf(\"%s\", %s);\n", "%%s", tokens[i].value);

            i = semi_index;
            continue;
        }
        // if elseif else
        if (current_token.type == TOKEN_KEYWORD && (strcmp(current_token.value, "if") == 0 || strcmp(current_token.value, "elseif") == 0 || strcmp(current_token.value, "else") == 0))
        {
            if (strcmp(current_token.value, "if") == 0)
            {
                current_token = tokens[++i];

                int end_condition = where_round_bracket_end(tokens, token_count, i);

                char c_condition[8192];
                transpile_expression(tokens, i + 1, end_condition, c_condition, 8192, curr_cls);

                i = end_condition + 1;

                symbol_table_step_into_next_child(&symbol_table);

                int end_body_if = where_figure_bracket_end(tokens, token_count, i);
                i++;
                current_token = tokens[i];

                char c_body_if[65536];
                c_body_if[0] = '\0';
                transpile_block_code(tokens, i, end_body_if, c_body_if, curr_cls, token_count);

                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\tif (%s)\n\t{\n%s\n\t}\n", c_condition, c_body_if);

                i = end_body_if;
                current_token = tokens[i];
                symbol_table_exit_scope(&symbol_table);
                continue;
            }
            else if (strcmp(current_token.value, "elseif") == 0)
            {
                current_token = tokens[++i];

                int end_condition = where_round_bracket_end(tokens, token_count, i);

                char c_condition[8192];
                transpile_expression(tokens, i + 1, end_condition, c_condition, 8192, curr_cls);

                i = end_condition + 1;

                symbol_table_step_into_next_child(&symbol_table);

                int end_body_elseif = where_figure_bracket_end(tokens, token_count, i);
                i++;
                current_token = tokens[i];

                char c_body_elseif[65536];
                c_body_elseif[0] = '\0';
                transpile_block_code(tokens, i, end_body_elseif, c_body_elseif, curr_cls, token_count);

                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\telse if (%s)\n\t{\n%s\n\t}\n", c_condition, c_body_elseif);

                i = end_body_elseif;
                current_token = tokens[i];
                symbol_table_exit_scope(&symbol_table);
                continue;
            }
            else if (strcmp(current_token.value, "else") == 0)
            {
                current_token = tokens[++i];

                symbol_table_step_into_next_child(&symbol_table);

                int end_body_else = where_figure_bracket_end(tokens, token_count, i);
                i++;
                current_token = tokens[i];

                char c_body_else[65536];
                c_body_else[0] = '\0';
                transpile_block_code(tokens, i, end_body_else, c_body_else, curr_cls, token_count);

                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\telse \n\t{\n%s\n\t}\n", c_body_else);

                i = end_body_else;
                current_token = tokens[i];
                symbol_table_exit_scope(&symbol_table);
                continue;
            }
        }
        // for while
        if (current_token.type == TOKEN_KEYWORD && (strcmp(current_token.value, "for") == 0 || strcmp(current_token.value, "while") == 0))
        {
            if (strcmp(current_token.value, "for") == 0)
            {

                current_token = tokens[++i]; // '('

                symbol_table_step_into_next_child(&symbol_table);

                int end_round_bracket_end = where_round_bracket_end(tokens, token_count, i);

                int first_semi = i + 1;
                while (first_semi < end_round_bracket_end && !(tokens[first_semi].type == TOKEN_SYMBOLS && strcmp(tokens[first_semi].value, ";") == 0))
                {
                    first_semi++;
                }

                int second_semi = first_semi + 1;
                while (second_semi < end_round_bracket_end && !(tokens[second_semi].type == TOKEN_SYMBOLS && strcmp(tokens[second_semi].value, ";") == 0))
                {
                    second_semi++;
                }

                // инициализация (int i = 0 или i = 0) без \t и \n
                char c_for_param1[1024] = "";
                int p1_start = i + 1;
                if (p1_start < first_semi)
                {
                    if (tokens[p1_start].type == TOKEN_TYPE)
                    {
                        char rhs[512] = "";
                        transpile_expression(tokens, p1_start + 3, first_semi, rhs, sizeof(rhs), curr_cls);
                        snprintf(c_for_param1, sizeof(c_for_param1), "%s %s = %s", type_convert(tokens[p1_start].value), tokens[p1_start + 1].value, rhs);
                    }
                    else
                    {
                        char rhs[512] = "";
                        transpile_expression(tokens, p1_start + 2, first_semi, rhs, sizeof(rhs), curr_cls);
                        snprintf(c_for_param1, sizeof(c_for_param1), "%s = %s", tokens[p1_start].value, rhs);
                    }
                }

                // условие (i < 5)
                char c_for_param2[1024] = "";
                if (first_semi + 1 < second_semi)
                {
                    transpile_expression(tokens, first_semi + 1, second_semi, c_for_param2, sizeof(c_for_param2), curr_cls);
                }

                // шаг (i++, i--, или присваивание i = i + 1)
                char c_for_param3[1024] = "";
                int p3_start = second_semi + 1;
                if (p3_start < end_round_bracket_end)
                {
                    int eq_idx = -1;
                    for (int k = p3_start; k < end_round_bracket_end; k++)
                    {
                        if (tokens[k].type == TOKEN_OPERATOR && strcmp(tokens[k].value, "=") == 0)
                        {
                            eq_idx = k;
                            break;
                        }
                    }

                    if (eq_idx != -1)
                    {
                        char lhs[512] = "", rhs[512] = "";
                        transpile_expression(tokens, p3_start, eq_idx, lhs, sizeof(lhs), curr_cls);
                        transpile_expression(tokens, eq_idx + 1, end_round_bracket_end, rhs, sizeof(rhs), curr_cls);
                        snprintf(c_for_param3, sizeof(c_for_param3), "%s = %s", lhs, rhs);
                    }
                    else
                    {
                        for (int k = p3_start; k < end_round_bracket_end; k++)
                        {
                            snprintf(c_for_param3 + strlen(c_for_param3), sizeof(c_for_param3) - strlen(c_for_param3), "%s", tokens[k].value);
                        }
                    }
                }

                i = end_round_bracket_end + 1;
                current_token = tokens[i];

                int end_for_body = where_figure_bracket_end(tokens, token_count, i);

                char c_for_body[65536];
                c_for_body[0] = '\0';
                transpile_block_code(tokens, i + 1, end_for_body, c_for_body, curr_cls, token_count);

                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\tfor (%s; %s; %s)\n\t{\n%s\t}\n", c_for_param1, c_for_param2, c_for_param3, c_for_body);

                i = end_for_body;
                current_token = tokens[i];
                symbol_table_exit_scope(&symbol_table);
                continue;
            }
            else if (strcmp(current_token.value, "while") == 0)
            {
                current_token = tokens[++i];

                int end_condition = where_round_bracket_end(tokens, token_count, i);

                char c_while_condition[8192];
                c_while_condition[0] = '\0';
                transpile_expression(tokens, i + 1, end_condition, c_while_condition, 8192, curr_cls);

                i = end_condition + 1;
                current_token = tokens[i];

                symbol_table_step_into_next_child(&symbol_table);

                int end_while_body = where_figure_bracket_end(tokens, token_count, i);

                char c_while_body[65536];
                c_while_body[0] = '\0';
                transpile_block_code(tokens, i + 1, end_while_body, c_while_body, curr_cls, token_count);

                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\twhile (%s)\n\t{\n\t%s\n\t}\n", c_while_condition, c_while_body);

                i = end_while_body;
                current_token = tokens[i];
                symbol_table_exit_scope(&symbol_table);
                continue;
            }
        }
        // call method и call function или this.get_value();)
        if ((current_token.type == TOKEN_IDENTIFIER || (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "this") == 0)) && ((tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "(") == 0) || (tokens[i + 1].type == TOKEN_SYMBOLS && strcmp(tokens[i + 1].value, ".") == 0)))
        {
            int semi_index = i;
            while (!(tokens[semi_index].type == TOKEN_SYMBOLS && strcmp(tokens[semi_index].value, ";") == 0))
            {
                semi_index++;
            }

            char c_call[4096] = "";
            transpile_expression(tokens, i, semi_index, c_call, sizeof(c_call), curr_cls);

            snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s;\n", c_call);

            i = semi_index;
            continue;
        }
        // return
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "return") == 0)
        {
            i++;
            int semi_index = i;
            while (semi_index < end_index && !(tokens[semi_index].type == TOKEN_SYMBOLS && strcmp(tokens[semi_index].value, ";") == 0))
            {
                semi_index++;
            }

            // 1. Пустой return;
            if (i == semi_index)
            {
                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\treturn;\n");
                i = semi_index;
                continue;
            }

            // 2. Возврат литерала массива: return [ ... ];
            if (tokens[i].type == TOKEN_BRACKET && strcmp(tokens[i].value, "[") == 0)
            {
                // Ищем текущую функцию в таблице символов, чтобы узнать тип и размерность возвращаемого массива
                Symbol *curr_fnc = NULL;
                Scope *sc = symbol_table.current_scope;
                while (sc && sc->parent)
                {
                    Scope *parent = sc->parent;
                    for (int k = 0; k < parent->child_count; k++)
                    {
                        if (parent->children[k] == sc)
                        {
                            // Ищем в parent символ функции, чей scope совпадает или идёт по порядку
                            for (int s = 0; s < parent->symbol_count; s++)
                            {
                                if (parent->symbols[s].kind == KIND_FUNCTION && parent->symbols[s].details.fnc.is_return_array)
                                {
                                    curr_fnc = &parent->symbols[s];
                                }
                            }
                            break;
                        }
                    }
                    if (curr_fnc)
                        break;
                    sc = parent;
                }

                const char *c_base = curr_fnc ? datatype_to_c_str(curr_fnc->details.fnc.return_type, curr_fnc->details.fnc.return_custom_name) : "int";
                int dims = curr_fnc ? curr_fnc->details.fnc.return_array_dimension : 1;

                char stars[64] = "";
                for (int s = 0; s < dims; s++)
                    strcat(stars, "*");

                // Создаём уникальную временную переменную (через номер токена i, чтобы не было конфликтов имён)
                char tmp_name[64];
                snprintf(tmp_name, sizeof(tmp_name), "_ret_arr_%d", i);

                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s%s %s;\n", c_base, stars, tmp_name);

                int close_br = where_square_bracket_end(tokens, semi_index, i);
                transpile_array_init(tokens, i, close_br, tmp_name, c_base, dims, curr_cls, output_block_c_code);

                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\treturn %s;\n", tmp_name);

                i = semi_index;
                continue;
            }

            // 3. Обычный return выражения (включая возврат уже существующей переменной-массива: return arr;)
            char c_return_expr[4096];
            transpile_expression(tokens, i, semi_index, c_return_expr, sizeof(c_return_expr), curr_cls);

            snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\treturn %s;\n", c_return_expr);

            i = semi_index;
            continue;
        }
    }
}
