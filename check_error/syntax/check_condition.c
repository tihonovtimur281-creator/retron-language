#include "../../compiler.h"

int check_condition(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];

        if (current_token.type == TOKEN_KEYWORD && (strcmp(current_token.value, "if") == 0 || strcmp(current_token.value, "elseif") == 0))
        {
            i++;
            current_token = tokens[i];

            int end_bracket_index = where_round_bracket_end(tokens, token_count, i);
            if (end_bracket_index == -1)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect condition in an 'if' or 'elseif' construct [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }

            i++;
            current_token = tokens[i];

            if (strcmp(current_token.value, ")") == 0)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: absence of a condition in a 'if' or 'elseif' construction [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
                continue;
            }

            while (i < end_bracket_index)
            {
                if (current_token.type == TOKEN_SYMBOLS)
                {
                    if (strcmp(current_token.value, ".") == 0)
                    {
                        Token old_token = tokens[i - 1];
                        Token next_token = tokens[i + 1];
                        if (next_token.type == TOKEN_IDENTIFIER && old_token.type == TOKEN_IDENTIFIER)
                        {
                            ;
                        }
                        else
                        {
                            snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: absence of a condition in a 'if' or 'elseif' construction [line: %d, column: %d]", current_token.line, current_token.column);
                            error_count++;
                            break;
                        }
                    }
                    else
                    {
                        snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: absence of a condition in a 'if' or 'elseif' construction [line: %d, column: %d]", current_token.line, current_token.column);
                        error_count++;
                        break;
                    }
                }
                else if (current_token.type == TOKEN_TYPE)
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: absence of a condition in a 'if' or 'elseif' construction [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                    break;
                }
                else if (current_token.type == TOKEN_KEYWORD)
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: absence of a condition in a 'if' or 'elseif' construction [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                    break;
                }
                else if (current_token.type == TOKEN_IDENTIFIER && tokens[i + 1].type == TOKEN_IDENTIFIER)
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: absence of a condition in a 'if' or 'elseif' construction [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                    break;
                }

                i++;
                current_token = tokens[i];
            }

            i++;
            current_token = tokens[i];

            if (current_token.type != TOKEN_BRACKET || strcmp(current_token.value, "{") != 0)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: absence of a 'if' or 'elseif' construction body [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
                continue;
            }
        }
        else if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "else") == 0)
        {
            Token next_token = tokens[i + 1];
            if (!(next_token.type == TOKEN_BRACKET && strcmp(next_token.value, "{") == 0))
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect spelling of the 'else' construct [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
        }
    }
    return error_count;
}