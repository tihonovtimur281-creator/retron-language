#include "../../compiler.h"

int check_break_and_continue_outside_loop(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];
        if (current_token.type == TOKEN_KEYWORD && (strcmp(current_token.value, "while") == 0 || strcmp(current_token.value, "while") == 0))
        {
            i++;
            current_token = tokens[i];

            i = where_round_bracket_end(tokens, token_count, i);

            i++;
            current_token = tokens[i];

            i = where_figure_bracket_end(tokens, token_count, i);
        }
        else if (current_token.type == TOKEN_KEYWORD && (strcmp(current_token.value, "continue") == 0 || strcmp(current_token.value, "break") == 0))
        {
            snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: 'break' or 'continue' outside a loop [line: %d, column: %d]", current_token.line, current_token.column);
            error_count++;
        }
    }
    return error_count;
}