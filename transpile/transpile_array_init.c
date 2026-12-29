#include "transpile.h"

// Рекурсивно генерирует malloc и заполнение для [...]:
// target_expr — имя с индексами (например "arr1" или "arr1[0]")
// c_base_type — базовый тип в C ("float", "double", "int", "char*" и т.д.)
// rem_dims    — сколько измерений осталось (для 2D на верхнем уровне = 2, внутри = 1)
void transpile_array_init(Token tokens[], int open_br, int close_br, const char *target_expr, const char *c_base_type, int rem_dims, const char *curr_cls, char *out_buf)
{
    // 1. Считаем количество элементов на текущем уровне (учитывая вложенные скобки)
    int elem_count = 0;
    int depth_sq = 0, depth_rd = 0;
    if (open_br + 1 < close_br)
    {
        elem_count = 1;
        for (int k = open_br + 1; k < close_br; k++)
        {
            if (tokens[k].type == TOKEN_BRACKET)
            {
                if (strcmp(tokens[k].value, "[") == 0)
                    depth_sq++;
                else if (strcmp(tokens[k].value, "]") == 0)
                    depth_sq--;
                else if (strcmp(tokens[k].value, "(") == 0)
                    depth_rd++;
                else if (strcmp(tokens[k].value, ")") == 0)
                    depth_rd--;
            }
            else if (depth_sq == 0 && depth_rd == 0 && tokens[k].type == TOKEN_SYMBOLS && strcmp(tokens[k].value, ",") == 0)
            {
                elem_count++;
            }
        }
    }

    // 2. Формируем указатели для текущего уровня: (rem_dims) звёздочек для типа и (rem_dims - 1) для sizeof
    char stars_ptr[64] = "";
    char stars_elem[64] = "";
    for (int s = 0; s < rem_dims; s++)
        strcat(stars_ptr, "*");
    for (int s = 0; s < rem_dims - 1; s++)
        strcat(stars_elem, "*");

    if (elem_count > 0)
    {
        snprintf(out_buf + strlen(out_buf), MAX_OUTPUT_STRING - strlen(out_buf), "\t%s = (%s%s)stdRetron_arr_set_size(NULL, %d, sizeof(%s%s));\n", target_expr, c_base_type, stars_ptr, elem_count - 1, c_base_type, stars_elem);
    }
    else
    {
        snprintf(out_buf + strlen(out_buf), MAX_OUTPUT_STRING - strlen(out_buf), "\t%s = NULL;\n", target_expr);
    }

    // 3. Разбираем каждый элемент между запятыми
    int idx = 0;
    int pos = open_br + 1;
    while (pos < close_br)
    {
        // Находим конец текущего элемента (запятая на нулевом уровне вложенности или close_br)
        int elem_end = pos;
        depth_sq = 0;
        depth_rd = 0;
        while (elem_end < close_br)
        {
            if (tokens[elem_end].type == TOKEN_BRACKET)
            {
                if (strcmp(tokens[elem_end].value, "[") == 0)
                    depth_sq++;
                else if (strcmp(tokens[elem_end].value, "]") == 0)
                    depth_sq--;
                else if (strcmp(tokens[elem_end].value, "(") == 0)
                    depth_rd++;
                else if (strcmp(tokens[elem_end].value, ")") == 0)
                    depth_rd--;
            }
            else if (depth_sq == 0 && depth_rd == 0 && tokens[elem_end].type == TOKEN_SYMBOLS && strcmp(tokens[elem_end].value, ",") == 0)
            {
                break;
            }
            elem_end++;
        }

        char next_target[512];
        snprintf(next_target, sizeof(next_target), "%s[%d]", target_expr, idx);

        // Если внутри снова '[', спускаемся рекурсивно на уровень глубже
        if (tokens[pos].type == TOKEN_BRACKET && strcmp(tokens[pos].value, "[") == 0)
        {
            int inner_close = where_square_bracket_end(tokens, close_br, pos);
            transpile_array_init(tokens, pos, inner_close, next_target, c_base_type, rem_dims - 1, curr_cls, out_buf);
        }
        else
        {
            // Обычное значение (число, строка, выражение)
            char val_c[2048];
            transpile_expression(tokens, pos, elem_end, val_c, sizeof(val_c), curr_cls);
            snprintf(out_buf + strlen(out_buf), MAX_OUTPUT_STRING - strlen(out_buf), "\t%s = %s;\n", next_target, val_c);
        }

        idx++;
        pos = elem_end + 1; // переходим за запятую
    }
}