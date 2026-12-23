#include "compiler.h"
#include "./transpile/transpile.h"

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");

    FILE *input_file = fopen("./examples/example.retron", "r");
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

    // printf("%d\n", token_count);
    // print_tokens(tokens, token_count);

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

    error_count = filling_symbol_table(errors, error_count, tokens, token_count);
    error_count = check_undeclared_variables(errors, error_count, tokens, token_count);
    error_count = check_undeclared_functions(errors, error_count, tokens, token_count);
    error_count = check_undeclared_field(errors, error_count, tokens, token_count);
    error_count = check_type_mismatch_during_assignment(errors, error_count, tokens, token_count);
    error_count = check_character_literal_overflow(errors, error_count, tokens, token_count);
    error_count = check_return_type(errors, error_count, tokens, token_count);
    error_count = check_function_call_arguments(errors, error_count, tokens, token_count);
    error_count = check_code_after_return(errors, error_count, tokens, token_count);
    error_count = check_break_and_continue_outside_loop(errors, error_count, tokens, token_count);
    error_count = check_type_in_input(errors, error_count, tokens, token_count);

    if (error_count > 0)
    {
        for (size_t i = 0; i < error_count; i++)
        {
            if (errors[i][0] != '\0')
            {
                printf("%s\n", errors[i]);
            }
        }
    }
    else
    {
        // логика компиляции
        char *c_out_string = malloc(MAX_OUTPUT_STRING);
        if (!c_out_string)
        {
            printf("Не удалось выделить память под выходной код\n");
        }
        else
        {
            symbol_table_reset_traversal(symbol_table.global_scope);
            symbol_table.current_scope = symbol_table.global_scope;

            transpile(tokens, token_count, c_out_string);

            FILE *out_file = fopen("./examples/example.c", "w");
            if (out_file)
            {
                fprintf(out_file, c_out_string);
                fclose(out_file);
                printf("Compiling successful. Retron file compiled in c\n");
            }
            free(c_out_string);
        }
    }

    fclose(input_file);
    free(tokens);

    symbol_table_free(&symbol_table);

    return 0;
}