#include "../../compiler.h"

int check_excessive_semicolon(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];
        if (current_token.type == TOKEN_SYMBOLS && strcmp(current_token.value, ";") == 0)
        {
            Token old_token = tokens[i - 1];
            Token next_token = tokens[i + 1];
            if ((old_token.type == TOKEN_SYMBOLS || old_token.type == TOKEN_OPERATOR || (old_token.type == TOKEN_BRACKET && !(strcmp(old_token.value, ")") == 0 || strcmp(old_token.value, "]") == 0)) || (next_token.type == TOKEN_BRACKET && strcmp(next_token.value, "{") == 0) || (old_token.type == TOKEN_KEYWORD && (strcmp(old_token.value, "class") == 0 || strcmp(old_token.value, "fun") == 0 || strcmp(old_token.value, "new") == 0)) || old_token.type == TOKEN_TYPE) && !(strcmp(old_token.value, "++") == 0 || strcmp(old_token.value, "--") == 0))
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: extra semicolon after '%s' [%d, %d]", old_token.value, old_token.line, old_token.column);
                error_count++;
            }
        }
    }
    return error_count;
}