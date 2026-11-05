#include "../../compiler.h"

int check_bracket_imbalance(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    char brackets[MAX_TOKENS];
    int bracket_count = 0;

    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];

        if (current_token.type == TOKEN_BRACKET)
        {
            if (current_token.value[0] == '(' || current_token.value[0] == '[' || current_token.value[0] == '{')
            {
                brackets[bracket_count] = current_token.value[0];
                bracket_count++;
            }
            else if (current_token.value[0] == ')')
            {
                if (bracket_count > 0 && brackets[bracket_count - 1] == '(')
                {
                    bracket_count--;
                }
                else
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: unclosed bracket '()' [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                }
            }
            else if (current_token.value[0] == ']')
            {
                if (bracket_count > 0 && brackets[bracket_count - 1] == '[')
                {
                    bracket_count--;
                }
                else
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: unclosed bracket '[]' [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                }
            }
            else if (current_token.value[0] == '}')
            {
                if (bracket_count > 0 && brackets[bracket_count - 1] == '{')
                {
                    bracket_count--;
                }
                else
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: unclosed bracket '{}' [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                }
            }
        }
    }
    if (bracket_count > 0)
    {
        char unclosed = brackets[bracket_count - 1];
        snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: Missing closing bracket for '%c' at the end of file\n", unclosed);
        error_count++;
    }

    return error_count;
}