#include "../compiler.h"

void print_tokens(Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        if (tokens[i].type == TOKEN_EOF)
        {
            printf("{ EOF, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_KEYWORD)
        {
            printf("{ KEYWORD, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_TYPE)
        {
            printf("{ TYPE, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_IDENTIFIER)
        {
            printf("{ IDENTIFIER, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_STRING)
        {
            printf("{ STRING, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_NUMBER)
        {
            printf("{ NUMBER, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_BOOL)
        {
            printf("{ BOOL, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_CHAR)
        {
            printf("{ CHAR, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_BRACKET)
        {
            printf("{ BRACKET, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_OPERATOR)
        {
            printf("{ OPERATOR, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_SYMBOLS)
        {
            printf("{ SYMBOLS, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_UNDEFINED)
        {
            printf("{ UNDEFINED, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
        else if (tokens[i].type == TOKEN_ERROR)
        {
            printf("{ ERROR, %s, %d, %d }\n", tokens[i].value, tokens[i].line, tokens[i].column);
        }
    }
}