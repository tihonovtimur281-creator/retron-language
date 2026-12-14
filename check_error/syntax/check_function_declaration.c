#include "../../compiler.h"

int check_function_declaration(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "fun") == 0)
        {
            if (!(tokens[i + 1].type == TOKEN_SYMBOLS && strcmp(tokens[i + 1].value, "->") == 0) ||
                !(tokens[i + 2].type == TOKEN_TYPE || tokens[i + 2].type == TOKEN_IDENTIFIER))
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: when declaring a function [line: %d, column: %d]", current_token.line, current_token.column);
                continue;
            }

            int cursor = i + 3;

            // Квадратные скобки только после типа: fun -> int[] foo()
            while (cursor + 1 < token_count && tokens[cursor].type == TOKEN_BRACKET && strcmp(tokens[cursor].value, "[") == 0 && tokens[cursor + 1].type == TOKEN_BRACKET && strcmp(tokens[cursor + 1].value, "]") == 0)
            {
                cursor += 2;
            }

            // Сразу за типом (и его []) обязано идти имя функции
            if (cursor >= token_count || tokens[cursor].type != TOKEN_IDENTIFIER)
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: when declaring a function [line: %d, column: %d]", current_token.line, current_token.column);
                continue;
            }
            cursor++; // переходим к '('

            Token bracket_token = tokens[cursor];
            if (bracket_token.type != TOKEN_BRACKET || strcmp(bracket_token.value, "(") != 0)
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: missing '(' [line: %d, column: %d]", current_token.line, current_token.column);
            }
            else
            {
                if (tokens[cursor + 1].type == TOKEN_BRACKET && strcmp(tokens[cursor + 1].value, ")") == 0)
                {
                    i = cursor + 1;
                    continue;
                }

                bool expect_param = true;
                int j = cursor + 1;

                while (j < token_count && !(tokens[j].type == TOKEN_BRACKET && strcmp(tokens[j].value, ")") == 0))
                {
                    if (expect_param)
                    {
                        if ((tokens[j].type == TOKEN_TYPE || tokens[j].type == TOKEN_IDENTIFIER) &&
                            tokens[j + 1].type == TOKEN_IDENTIFIER)
                        {
                            int after_param = j + 2;
                            while (after_param + 1 < token_count && tokens[after_param].type == TOKEN_BRACKET && strcmp(tokens[after_param].value, "[") == 0 && tokens[after_param + 1].type == TOKEN_BRACKET && strcmp(tokens[after_param + 1].value, "]") == 0)
                            {
                                after_param += 2;
                            }

                            if ((tokens[after_param].type == TOKEN_SYMBOLS && strcmp(tokens[after_param].value, ",") == 0) ||
                                (tokens[after_param].type == TOKEN_BRACKET && strcmp(tokens[after_param].value, ")") == 0))
                            {
                                expect_param = false;
                                j = after_param;
                                continue;
                            }
                        }

                        snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: expected parameter type and name [line: %d, column: %d]", tokens[j].line, tokens[j].column);
                        break;
                    }
                    else
                    {
                        if (tokens[j].type == TOKEN_SYMBOLS && strcmp(tokens[j].value, ",") == 0)
                        {
                            expect_param = true;
                            j++;
                            continue;
                        }

                        snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: expected ',' between function parameters [line: %d, column: %d]", tokens[j].line, tokens[j].column);
                        break;
                    }
                }

                if (j < token_count && tokens[j].type == TOKEN_BRACKET && strcmp(tokens[j].value, ")") == 0)
                {
                    if (expect_param)
                    {
                        snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: trailing comma or missing parameter before ')' [line: %d, column: %d]", tokens[j].line, tokens[j].column);
                    }
                }

                i = j;
            }
        }

        if (current_token.type == TOKEN_SYMBOLS && strcmp(current_token.value, "->") == 0)
        {
            Token old_token = tokens[i - 1];
            if (old_token.type != TOKEN_KEYWORD || strcmp(old_token.value, "fun") != 0)
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: using '->' without the 'fun' keyword [line: %d, column: %d]", current_token.line, current_token.column);
            }
        }
    }
    return error_count;
}