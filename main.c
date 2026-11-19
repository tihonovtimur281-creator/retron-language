#include "compiler.h"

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

    int error_count = 0;
    char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN];

    int token_count = lexer(input_file, tokens);

    printf("%d\n", token_count);

    for (size_t i = 0; i < token_count; i++)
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
    error_count = check_undefined(errors, error_count, tokens, token_count);
    error_count = check_error_token(errors, error_count, tokens, token_count);
    error_count = check_bracket_imbalance(errors, error_count, tokens, token_count);
    error_count = check_presence_semicolon(errors, error_count, tokens, token_count);
    error_count = check_excessive_semicolon(errors, error_count, tokens, token_count);
    error_count = check_function_declaration(errors, error_count, tokens, token_count);
    error_count = check_class_declaration(errors, error_count, tokens, token_count);
    error_count = check_expression(errors, error_count, tokens, token_count);
    error_count = check_loop(errors, error_count, tokens, token_count);
    error_count = check_condition(errors, error_count, tokens, token_count);
    error_count = check_io(errors, error_count, tokens, token_count);
    if (error_count > 0)
    {
        for (size_t i = 0; i < error_count; i++)
        {
            printf("%s\n", errors[i]);
        }
    }
    else
    {
        // логика компиляции
    }

    fclose(input_file);
    free(tokens);

    return 0;
}