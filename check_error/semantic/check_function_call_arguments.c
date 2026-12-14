#include "../../compiler.h"
#include "../../helpers/expression_parser.h"

int check_function_call_arguments(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    symbol_table.current_scope = symbol_table.global_scope;
    symbol_table_reset_traversal(symbol_table.global_scope);
    bool pending_for_scope = false;

    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];

        if (current_token.type == TOKEN_KEYWORD)
        {
            if (strcmp(current_token.value, "class") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                i += 2;
                continue;
            }
            if (strcmp(current_token.value, "fun") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                while (i < token_count && !(tokens[i].type == TOKEN_BRACKET && strcmp(tokens[i].value, "(") == 0))
                {
                    i++;
                }
                int end_p = where_round_bracket_end(tokens, token_count, i);
                if (end_p > i)
                    i = end_p + 1;
                continue;
            }
            if (strcmp(current_token.value, "for") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                pending_for_scope = true;
                i++;
                continue;
            }
            if (strcmp(current_token.value, "while") == 0 || strcmp(current_token.value, "if") == 0 || strcmp(current_token.value, "elseif") == 0)
            {
                i++;
                int end_cond = where_round_bracket_end(tokens, token_count, i);
                int cond_pos = i + 1;
                if (cond_pos < end_cond)
                {
                    evaluate_expression(tokens, token_count, &cond_pos, errors, &error_count);
                }
                if (end_cond > i)
                    i = end_cond + 1;
                symbol_table_step_into_next_child(&symbol_table);
                continue;
            }
            if (strcmp(current_token.value, "else") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                i++;
                continue;
            }
            if (strcmp(current_token.value, "echo") == 0)
            {
                int pos = i + 1;
                while (pos < token_count && !(tokens[pos].type == TOKEN_SYMBOLS && strcmp(tokens[pos].value, ";") == 0))
                {
                    if (tokens[pos].type == TOKEN_SYMBOLS && strcmp(tokens[pos].value, ",") == 0)
                    {
                        pos++;
                        continue;
                    }
                    int prev_pos = pos;
                    evaluate_expression(tokens, token_count, &pos, errors, &error_count);
                    if (pos <= prev_pos)
                        pos = prev_pos + 1;
                }
                if (pos > i)
                    i = pos;
                continue;
            }
            if (strcmp(current_token.value, "return") == 0)
            {
                while (i < token_count && !(tokens[i].type == TOKEN_SYMBOLS && strcmp(tokens[i].value, ";") == 0))
                {
                    i++;
                }
                continue;
            }
        }

        if (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "{") == 0)
        {
            if (pending_for_scope)
                pending_for_scope = false;
            else
                symbol_table_step_into_next_child(&symbol_table);
            continue;
        }

        if (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "}") == 0)
        {
            symbol_table_exit_scope(&symbol_table);
            continue;
        }

        // Пропускаем объявления переменных и массивов (например: int x;, float arr[] = ...;, Person p = ...;)
        if (current_token.type == TOKEN_TYPE ||
            (current_token.type == TOKEN_IDENTIFIER && i + 1 < token_count && tokens[i + 1].type == TOKEN_IDENTIFIER))
        {
            i++; // переходим на имя переменной
            while (i + 1 < token_count && tokens[i + 1].type == TOKEN_BRACKET && (strcmp(tokens[i + 1].value, "[") == 0 || strcmp(tokens[i + 1].value, "]") == 0))
            {
                i++; // пропускаем [] в объявлении массива
            }
            continue;
        }

        // Пропускаем правую часть '=', так как её уже проверил check_type_mismatch_during_assignment
        if (current_token.type == TOKEN_OPERATOR && strcmp(current_token.value, "=") == 0)
        {
            while (i + 1 < token_count && !(tokens[i + 1].type == TOKEN_SYMBOLS && strcmp(tokens[i + 1].value, ";") == 0) && !(tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, ")") == 0))
            {
                i++;
            }
            continue;
        }

        // Самостоятельные вызовы функций или цепочки методов
        bool is_call_start = false;
        if (current_token.type == TOKEN_IDENTIFIER && i + 1 < token_count)
        {
            if (tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "(") == 0 &&
                !(i > 0 && tokens[i - 1].type == TOKEN_KEYWORD && strcmp(tokens[i - 1].value, "new") == 0))
            {
                is_call_start = true;
            }
            else if ((tokens[i + 1].type == TOKEN_SYMBOLS && strcmp(tokens[i + 1].value, ".") == 0) || (tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "[") == 0))
            {
                is_call_start = true;
            }
        }
        else if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "this") == 0 && i + 1 < token_count && tokens[i + 1].type == TOKEN_SYMBOLS && strcmp(tokens[i + 1].value, ".") == 0)
        {
            is_call_start = true;
        }

        if (is_call_start)
        {
            int expr_pos = i;
            evaluate_expression(tokens, token_count, &expr_pos, errors, &error_count);
            if (expr_pos > i)
            {
                i = expr_pos - 1;
            }
            continue;
        }
    }

    return error_count;
}
