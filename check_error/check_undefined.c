#include "../compiler.h"

int check_undefined(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        if (tokens[i].type == TOKEN_UNDEFINED)
        {
            sprintf(errors[error_count], "Error unknow symbol %s\n", tokens[i].value);
            error_count++;
        }   
    }
    return error_count;
}