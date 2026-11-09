#include "../../compiler.h"

int check_function_declaration(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "fun") == 0)
        {
            if (!(tokens[i + 1].type == TOKEN_SYMBOLS && strcmp(tokens[i + 1].value, "->") == 0) ||
                !(tokens[i + 2].type == TOKEN_TYPE || tokens[i + 2].type == TOKEN_IDENTIFIER) ||
                !(tokens[i + 3].type == TOKEN_IDENTIFIER))
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: when declaring a function [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
            Token bracket_token = tokens[i + 4];
            if (bracket_token.type != TOKEN_BRACKET && strcmp(bracket_token.value, "(") != 0)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: missing '(' [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
            else
            {
                int j = i + 4;
                while (!(tokens[j].type == TOKEN_BRACKET && strcmp(tokens[j].value, ")") == 0))
                {
                    if (tokens[j].type == TOKEN_TYPE && tokens[j + 1].type == TOKEN_IDENTIFIER && ((tokens[j + 2].type == TOKEN_SYMBOLS && strcmp(tokens[j + 2].value, ",") == 0) || (tokens[j + 2].type == TOKEN_BRACKET && strcmp(tokens[j + 2].value, ")") == 0)))
                    {
                        j += 2;
                        continue;
                    }
                    else if (tokens[j].type == TOKEN_IDENTIFIER && tokens[j + 1].type == TOKEN_IDENTIFIER && ((tokens[j + 2].type == TOKEN_SYMBOLS && strcmp(tokens[j + 2].value, ",") == 0) || (tokens[j + 2].type == TOKEN_BRACKET && strcmp(tokens[j + 2].value, ")") == 0)))
                    {
                        j += 2;
                        continue;
                    }
                    else if (tokens[j].type == TOKEN_SYMBOLS && strcmp(tokens[j].value, ",") == 0)
                    {
                        j++;
                        continue;
                    }
                    else if (tokens[j].type == TOKEN_BRACKET && strcmp(tokens[j].value, "(") == 0)
                    {
                        j++;
                        continue;
                    }

                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect spelling of function parameters [line: %d, column: %d]", tokens[j].line, tokens[j].column);
                    error_count++;

                    j++;
                }
            }
        }
        if (current_token.type == TOKEN_SYMBOLS && strcmp(current_token.value, "->") == 0)
        {
            Token old_token = tokens[i - 1];
            if (old_token.type != TOKEN_KEYWORD && strcmp(old_token.value, "fun") != 0)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: using '->' without the 'fun' keyword [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
        }
    }
    return error_count;
}