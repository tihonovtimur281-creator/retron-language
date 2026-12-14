#include "../../compiler.h"

int check_undeclared_variables(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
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
                i += 2; // пропускаем имя класса и {
                continue;
            }
            if (strcmp(current_token.value, "fun") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                while (i < token_count && !(tokens[i].type == TOKEN_BRACKET && strcmp(tokens[i].value, "(") == 0))
                {
                    i++;
                }
                i = where_round_bracket_end(tokens, token_count, i) + 1; // пропускаем параметры и {
                continue;
            }
            if (strcmp(current_token.value, "for") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                pending_for_scope = true;
                i++; // '('
                continue;
            }
            if (strcmp(current_token.value, "while") == 0 || strcmp(current_token.value, "if") == 0 || strcmp(current_token.value, "elseif") == 0)
            {
                i++; // (
                int end_cond = where_round_bracket_end(tokens, token_count, i);
                // Проверяем переменные внутри условия
                for (int j = i + 1; j < end_cond; j++)
                {
                    if (tokens[j].type == TOKEN_IDENTIFIER &&
                        !(j > 0 && tokens[j - 1].type == TOKEN_SYMBOLS && strcmp(tokens[j - 1].value, ".") == 0) &&
                        !(j + 1 < token_count && tokens[j + 1].type == TOKEN_BRACKET && strcmp(tokens[j + 1].value, "(") == 0))
                    {
                        if (symbol_table_lookup(&symbol_table, tokens[j].value) == NULL)
                            snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of undeclared variable [line: %d, column: %d]", tokens[j].line, tokens[j].column);
                    }
                }
                i = end_cond + 1; // ) и {
                symbol_table_step_into_next_child(&symbol_table);
                continue;
            }
            if (strcmp(current_token.value, "else") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                i++; // {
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

        if (current_token.type == TOKEN_TYPE)
        {
            i++;
            continue;
        }
        if (current_token.type == TOKEN_IDENTIFIER && i + 1 < token_count && tokens[i + 1].type == TOKEN_IDENTIFIER)
        {
            i++;
            continue;
        }

        if (current_token.type == TOKEN_IDENTIFIER)
        {
            bool is_after_dot = (i > 0 && tokens[i - 1].type == TOKEN_SYMBOLS && strcmp(tokens[i - 1].value, ".") == 0);
            bool is_after_new = (i > 0 && tokens[i - 1].type == TOKEN_KEYWORD && strcmp(tokens[i - 1].value, "new") == 0);
            bool is_func_call = (i + 1 < token_count && tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "(") == 0);

            if (!is_after_dot && !is_after_new && !is_func_call)
            {
                if (symbol_table_lookup(&symbol_table, current_token.value) == NULL)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of undeclared variable [line: %d, column: %d]", current_token.line, current_token.column);
                }
            }
        }
    }
    return error_count;
}
