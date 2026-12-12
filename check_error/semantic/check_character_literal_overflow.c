#include "../../compiler.h"

int check_character_literal_overflow(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];
        if (current_token.type == TOKEN_CHAR)
        {
            if (current_token.value[1] == '\\')
            {
                if (current_token.value[3] == '\'')
                {
                    continue;
                }
                else
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: character literal overflow [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                }
            }
            else
            {
                if (current_token.value[2] == '\'')
                {
                    continue;
                }
                else
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: character literal overflow [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                }
            }
        }
    }
    return error_count;
}
