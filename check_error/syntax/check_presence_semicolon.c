#include "../../compiler.h"

int check_presence_semicolon(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];
        Token next_token = tokens[i + 1];
        if (current_token.type == TOKEN_IDENTIFIER || current_token.type == TOKEN_BOOL || current_token.type == TOKEN_NUMBER || current_token.type == TOKEN_CHAR || current_token.type == TOKEN_STRING || (current_token.type == TOKEN_BRACKET && (current_token.value[0] == ')' || current_token.value[0] == ']')) || (current_token.type == TOKEN_KEYWORD && (strcmp(current_token.value, "return") == 0 || strcmp(current_token.value, "input") == 0) || strcmp(current_token.value, "echo") == 0))
        {
            if (next_token.type != TOKEN_OPERATOR && !(next_token.type == TOKEN_SYMBOLS && (strcmp(next_token.value, ";") == 0 || strcmp(next_token.value, ",") == 0)) && !(next_token.type == TOKEN_BRACKET && next_token.value[0] == '{'))
            {
                if (next_token.line > current_token.line || next_token.type == TOKEN_EOF)
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: absence of a semicolon after '%s' [line: %d, column: %d]", current_token.value, current_token.line, current_token.column + (int)strlen(current_token.value));
                    if (error_count >= MAX_ERRORS)
                    {
                        break;
                    }
                    error_count++;
                }
            }
        }
    }
    return error_count;
}