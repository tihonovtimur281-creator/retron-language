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
        printf("{ %d, %s }\n", tokens[i].type, tokens[i].value);
    }

    fclose(input_file);
    free(tokens);

    return 0;
}