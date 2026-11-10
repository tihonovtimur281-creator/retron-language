#include "../../compiler.h"

int check_class_declaration(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "class") == 0)
        {
            if (!(tokens[i + 1].type == TOKEN_IDENTIFIER && tokens[i + 2].type == TOKEN_BRACKET && strcmp(tokens[i + 2].value, "{") == 0))
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: when declaring a class [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
        }
        if (current_token.type == TOKEN_IDENTIFIER && tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "{") == 0)
        {
            if (i - 1 >= 0 && !(tokens[i - 1].type == TOKEN_KEYWORD && strcmp(tokens[i - 1].value, "class") == 0))
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: no such construction exists [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
            else if (i - 1 < 0)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: no such construction exists [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
        }
    }
    return error_count;
}
