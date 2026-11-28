#include "../compiler.h"

int filling_symbol_table(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    symbol_table_init(&symbol_table);

    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];
        // классы
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "class") == 0)
        {
            i++;
            current_token = tokens[i];

            Symbol sym = {
                .kind = KIND_CLASS,
            };
            snprintf(sym.name, MAX_TOKEN_VALUE_LEN, current_token.value);

            Scope scope = {
                .symbol_count = 0,
                .parent = symbol_table.current_scope,
            };

            int end_class_index = where_figure_bracket_end(tokens, token_count, i);
            i++;
            current_token = tokens[i];
            while(i<end_class_index)
            {
                // методы
                // поля
                // массивы
                i++;
                current_token = tokens[i];
            }
            i=end_class_index;
            current_token = tokens[i];

            sym.details.cls.class_scope = &scope;

            bool boolean = symbol_table_add(&symbol_table, sym);
            if (!boolean)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a class [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
            continue;
        }
        // функции
        // массивы
        if (current_token.type == TOKEN_TYPE && tokens[i + 1].type == TOKEN_IDENTIFIER && tokens[i + 2].type == TOKEN_BRACKET && strcmp(tokens[i + 2].value, "[") == 0)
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
                .details.var.is_array = true,
                .details.var.line = current_token.line,
                .details.var.column = current_token.column,
                .details.var.type = type,
            };
            snprintf(sym.name, MAX_TOKEN_VALUE_LEN, current_token.value);

            i++;
            current_token = tokens[i];

            int array_dimension = 0;
            while (tokens[i + 1].type == TOKEN_BRACKET && (strcmp(tokens[i + 1].value, "[") == 0 || strcmp(tokens[i + 1].value, "]") == 0))
            {
                if (current_token.type == TOKEN_BRACKET || strcmp(current_token.value, "]") == 0)
                {
                    array_dimension++;
                }

                i++;
                current_token = tokens[i];
            }
            sym.details.var.array_dimension = array_dimension;

            bool boolean = symbol_table_add(&symbol_table, sym);
            if (!boolean)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a variable [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
            continue;
        }
        // массив объектов
        if (current_token.type == TOKEN_IDENTIFIER && tokens[i + 1].type == TOKEN_IDENTIFIER && tokens[i + 2].type == TOKEN_BRACKET && strcmp(tokens[i + 2].value, "[") == 0)
        {
            Symbol *type = symbol_table_lookup(&symbol_table, current_token.value);
            if (type == NULL || type->kind != KIND_CLASS)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: use of an undeclared type [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
                continue;
            }

            i++;
            current_token = tokens[i];

            Symbol sym = {
                .kind = KIND_VARIABLE,
                .details.var.is_array = true,
                .details.var.line = current_token.line,
                .details.var.column = current_token.column,
                .details.var.type = TYPE_CUSTOM};
            snprintf(sym.name, MAX_TOKEN_VALUE_LEN, current_token.value);
            snprintf(sym.details.var.custom_type_name, MAX_TOKEN_VALUE_LEN, tokens[i - 1].value);

            i++;
            current_token = tokens[i];

            int array_dimension = 0;
            while (tokens[i + 1].type == TOKEN_BRACKET && (strcmp(tokens[i + 1].value, "[") == 0 || strcmp(tokens[i + 1].value, "]") == 0))
            {
                if (current_token.type == TOKEN_BRACKET || strcmp(current_token.value, "]") == 0)
                {
                    array_dimension++;
                }

                i++;
                current_token = tokens[i];
            }
            sym.details.var.array_dimension = array_dimension;

            bool boolean = symbol_table_add(&symbol_table, sym);
            if (!boolean)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a variable [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
                continue;
            }
        }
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
                continue;
            }
        }
        // объекты
        if (current_token.type == TOKEN_IDENTIFIER && tokens[i + 1].type == TOKEN_IDENTIFIER)
        {
            Symbol *type = symbol_table_lookup(&symbol_table, current_token.value);
            if (type == NULL || type->kind != KIND_CLASS)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: use of an undeclared type [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
                continue;
            }

            i++;
            current_token = tokens[i];

            Symbol sym = {
                .kind = KIND_VARIABLE,
                .details.var.is_array = false,
                .details.var.line = current_token.line,
                .details.var.column = current_token.column,
                .details.var.type = TYPE_CUSTOM};
            snprintf(sym.name, MAX_TOKEN_VALUE_LEN, current_token.value);
            snprintf(sym.details.var.custom_type_name, MAX_TOKEN_VALUE_LEN, tokens[i - 1].value);

            bool boolean = symbol_table_add(&symbol_table, sym);
            if (!boolean)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a variable [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
                continue;
            }
        }
        // новая область видимости
        // выход из области видимости
    }
    return error_count;
}