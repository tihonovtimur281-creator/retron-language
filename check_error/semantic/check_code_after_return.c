#include "../../compiler.h"

int check_code_after_return(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "return") == 0)
        {
            while (current_token.type != TOKEN_SYMBOLS || strcmp(current_token.value, ";") != 0)
            {
                i++;
                current_token = tokens[i];
            }

            i++;
            current_token = tokens[i];

            if (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "}") == 0)
            {
                continue;
            }
            else
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: code after 'return' [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
        }
    }
    return error_count;
}