#include "compiler.h"

char custom_types[MAX_CLASSES][MAX_TOKEN_VALUE_LEN];
int custom_types_count = 0;

int main(void)
{
    FILE *input_file = fopen("example.retron", "r");
    if (!input_file)
    {
        printf("Ошибка чтения файла");
        return 1;
    }

    Token *tokens = malloc(sizeof(Token) * MAX_TOKENS);
    if (!tokens)
    {
        printf("Не удалось выделить память\n");
        fclose(input_file);
        return 1;
    }

    int token_count = lexer(input_file, tokens);

    printf("%d\n", token_count);

    for (size_t i = 0; i < token_count; i++)
    {
        if (tokens[i].type == TOKEN_EOF)
        {
            printf("{ EOF, %s }\n", tokens[i].value);
        } 
        else if (tokens[i].type == TOKEN_KEYWORD)
        {
            printf("{ KEYWORD, %s }\n", tokens[i].value);
        }
        else if (tokens[i].type == TOKEN_TYPE)
        {
            printf("{ TYPE, %s }\n", tokens[i].value);
        }
        else if (tokens[i].type == TOKEN_IDENTIFIER)
        {
            printf("{ IDENTIFIER, %s }\n", tokens[i].value);
        }
        else if (tokens[i].type == TOKEN_STRING)
        {
            printf("{ STRING, %s }\n", tokens[i].value);
        }
        else if (tokens[i].type == TOKEN_NUMBER)
        {
            printf("{ NUMBER, %s }\n", tokens[i].value);
        }
        else if (tokens[i].type == TOKEN_BOOL)
        {
            printf("{ BOOL, %s }\n", tokens[i].value);
        }
        else if (tokens[i].type == TOKEN_CHAR)
        {
            printf("{ CHAR, %s }\n", tokens[i].value);
        }
        else if (tokens[i].type == TOKEN_BRACKET)
        {
            printf("{ BRACKET, %s }\n", tokens[i].value);
        }
        else if (tokens[i].type == TOKEN_OPERATOR)
        {
            printf("{ OPERATOR, %s }\n", tokens[i].value);
        }
        else if (tokens[i].type == TOKEN_SYMBOLS)
        {
            printf("{ SYMBOLS, %s }\n", tokens[i].value);
        }
        else if (tokens[i].type == TOKEN_UNDEFINED)
        {
            printf("{ UNDEFINED, %s }\n", tokens[i].value);
        }
    }

    fclose(input_file);
    free(tokens);

    return 0;
}