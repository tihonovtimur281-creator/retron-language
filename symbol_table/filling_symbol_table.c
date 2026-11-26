#include "../compiler.h"

int filling_symbol_table(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    symbol_table_init(&symbol_table);

    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];
        // переменные
        if (current_token.type == TOKEN_TYPE)
        {
            DataType type;
            if (strcmp(current_token.value, "char") == 0)
            {
                type = TYPE_CHAR;
            }
            else if (strcmp(current_token.value, "bool") == 0)
            {
                type = TYPE_BOOL;
            }
            else if (strcmp(current_token.value, "short") == 0)
            {
                type = TYPE_SHORT;
            }
            else if (strcmp(current_token.value, "int") == 0)
            {
                type = TYPE_INT;
            }
            else if (strcmp(current_token.value, "long") == 0)
            {
                type = TYPE_LONG;
            }
            else if (strcmp(current_token.value, "float") == 0)
            {
                type = TYPE_FLOAT;
            }
            else if (strcmp(current_token.value, "double") == 0)
            {
                type = TYPE_DOUBLE;
            }
            else if (strcmp(current_token.value, "string") == 0)
            {
                type = TYPE_STRING;
            }

            i++;
            current_token = tokens[i];

            Symbol sym = {
                .kind = KIND_VARIABLE,
                .details.var.is_array = false,
                .details.var.line = current_token.line,
                .details.var.column = current_token.column,
                .details.var.type = type};
            snprintf(sym.name, MAX_TOKEN_VALUE_LEN, current_token.value);
            bool boolean = symbol_table_add(&symbol_table, sym);
            if (!boolean)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a variable [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
        }
        // объекты
        // функции
        // классы
    }
    return error_count;
}