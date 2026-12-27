#include "../compiler.h"

int where_round_bracket_end(Token tokens[], int token_count, int index_start_bracket)
{
    if (index_start_bracket < 0 || index_start_bracket >= token_count)
    {
        return -1;
    }

    Token current_token = tokens[index_start_bracket];
    if (current_token.type != TOKEN_BRACKET || strcmp(current_token.value, "(") != 0)
    {
        return -1;
    }

    int balance = 0;
    for (int i = index_start_bracket; i < token_count; i++)
    {
        if (tokens[i].type == TOKEN_BRACKET)
        {
            if (strcmp(tokens[i].value, "(") == 0)
            {
                balance++;
            }
            else if (strcmp(tokens[i].value, ")") == 0)
            {
                balance--;
                if (balance == 0)
                {
                    return i;
                }
            }
        }
    }

    return -1;
}
int where_figure_bracket_end(Token tokens[], int token_count, int index_start_bracket)
{
    if (index_start_bracket < 0 || index_start_bracket >= token_count)
    {
        return -1;
    }

    Token current_token = tokens[index_start_bracket];
    if (current_token.type != TOKEN_BRACKET || strcmp(current_token.value, "{") != 0)
    {
        return -1;
    }

    int balance = 0;
    for (int i = index_start_bracket; i < token_count; i++)
    {
        if (tokens[i].type == TOKEN_BRACKET)
        {
            if (strcmp(tokens[i].value, "{") == 0)
            {
                balance++;
            }
            else if (strcmp(tokens[i].value, "}") == 0)
            {
                balance--;
                if (balance == 0)
                {
                    return i;
                }
            }
        }
    }

    return -1;
}
int where_square_bracket_end(Token tokens[], int token_count, int index_start_bracket)
{
    if (index_start_bracket < 0 || index_start_bracket >= token_count)
    {
        return -1;
    }

    Token current_token = tokens[index_start_bracket];
    if (current_token.type != TOKEN_BRACKET || strcmp(current_token.value, "[") != 0)
    {
        return -1;
    }

    int balance = 0;
    for (int i = index_start_bracket; i < token_count; i++)
    {
        if (tokens[i].type == TOKEN_BRACKET)
        {
            if (strcmp(tokens[i].value, "[") == 0)
            {
                balance++;
            }
            else if (strcmp(tokens[i].value, "]") == 0)
            {
                balance--;
                if (balance == 0)
                {
                    return i;
                }
            }
        }
    }

    return -1;
}