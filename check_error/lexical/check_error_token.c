#include "../../compiler.h"

int check_error_token(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        if (tokens[i].type == TOKEN_ERROR)
        {
            sprintf(errors[error_count], "LexError: %s", tokens[i].value);
            if (error_count >= MAX_ERRORS)
            {
                break;
            }
            error_count++;
        }
    }
    return error_count;
}