#include "transpile.h"
#include "../helpers/expression_parser.h"

static void transpile_block_code(Token tokens[], int start_index, int end_index, char output_block_c_code[MAX_OUTPUT_STRING]);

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

void transpile(Token tokens[], int token_count, char output_string[MAX_OUTPUT_STRING])
{
    Token current_token;

    char *headers = "#include <stdio.h>\n#include <locale.h>\n#include <stdlib.h>\n#include <string.h>\n#include <ctype.h>\n#include <math.h>\n#include <stdbool.h>\n\n\n";
    snprintf(output_string, MAX_OUTPUT_STRING, headers);

    // stdfunctions
    char *string_stdfunction_sum_string = "const char* stdRetron_sum_strings(char* str1, char* str2)\n{\n\tchar* return_str = (char*)malloc(strlen(str1) + strlen(str2) + 1);\n\tsnprintf(return_str, strlen(str1) + strlen(str2) + 1, \"%%s%%s\", str1, str2);\n\treturn return_str;\n}\n\n\n";
    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "%s", string_stdfunction_sum_string);

    char *string_print_stdfunction = "#define GET_FORMAT(x) _Generic((x), \\\n\tbool:               \"%%d\",   \\\n\tchar:               \"%%c\",   \\\n\tshort:              \"%%hd\",  \\\n\tint:                \"%%d\",   \\\n\tlong long:          \"%%lld\", \\\n\tfloat:              \"%%f\",   \\\n\tdouble:             \"%%f\",   \\\n\tchar *:             \"%%s\",   \\\n\tconst char *:       \"%%s\",   \\\n\tdefault:            \"%%p\"    \\\n)\n\n#define stdRetron_print(x) printf(GET_FORMAT(x), (x))\n\n\n";
    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "%s", string_print_stdfunction);

    // classes
    for (int i = 0; i < token_count; i++)
    {
        current_token = tokens[i];
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "class") == 0)
        {
            current_token = tokens[++i];
            Token name_class_token = current_token;
            snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "typedef struct %s {\n", name_class_token.value);

            i++;
            current_token = tokens[i];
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
                                snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\t%s (*%s)(struct %s this, %s);\n", tokens[index_return_type].value, tokens[index_name_method].value, name_class_token.value, params);
                            }
                            else
                            {
                                snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\t%s (*%s)(struct %s this);\n", tokens[index_return_type].value, tokens[index_name_method].value, name_class_token.value);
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
                                snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\t%s%s (*%s)(struct %s this, %s);\n", tokens[index_return_type].value, zvezdocki, tokens[index_name_method].value, name_class_token.value, params);
                            }
                            else
                            {
                                snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\t%s%s (*%s)(struct %s this);\n", tokens[index_return_type].value, zvezdocki, tokens[index_name_method].value, name_class_token.value);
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
            // realisation method
            // realisation constructor
        }
    }
    // function возвращающие массив и нет
    // main
    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "int main(int argc, char const *argv[])\n{\n");
    // code
    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\tsetlocale(LC_ALL, \".UTF-8\");\n\n");
    transpile_block_code(tokens, 0, token_count, output_string + strlen(output_string));
    // }
    snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "\treturn 0;\n}\n");
}
// snprintf(output_string + strlen(output_string), MAX_OUTPUT_STRING - strlen(output_string), "");

// функция для компиляции блока кода
static void transpile_block_code(Token tokens[], int start_index, int end_index, char output_block_c_code[MAX_OUTPUT_STRING])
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
                        transpile_array_init(tokens, rhs_start, close_br, name_array, type_array, dims, NULL, output_block_c_code);
                    }
                    else
                    {
                        char rhs_c[4096];
                        transpile_expression(tokens, rhs_start, tmp, rhs_c, sizeof(rhs_c), NULL);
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

                char *curr_cls = NULL;
                char c_expr[8192];
                transpile_expression(tokens, start_expr, end_expr, c_expr, MAX_OUTPUT_STRING, curr_cls);

                snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s %s = %s;\n", type_convert(current_token.value), tokens[i + 1].value, c_expr);

                i = end_expr;
                continue;
            }
        }
        // присваивание переменным и массивам и полям
        // объявления объектов
        // echo
        // input
        // if elseif else
        // for while
        // new
        // call function
        // call method
        // {}
        if (current_token.type == TOKEN_BRACKET && (strcmp(current_token.value, "{") == 0 || strcmp(current_token.value, "}") == 0))
        {
            snprintf(output_block_c_code + strlen(output_block_c_code), MAX_OUTPUT_STRING - strlen(output_block_c_code), "\t%s\n", current_token.value);

            continue;
        }
    }
}
