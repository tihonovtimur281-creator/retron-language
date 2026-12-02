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

            Scope *scope = (Scope *)malloc(sizeof(Scope));
            if (!scope)
            {
                printf("Memory allocation error (class_scope)\n");
                exit(1);
            }
            scope->symbol_count = 0;
            scope->parent = symbol_table.current_scope;

            i++;
            current_token = tokens[i];
            int end_class_index = where_figure_bracket_end(tokens, token_count, i);
            i++;
            current_token = tokens[i];
            while (i < end_class_index)
            {
                // методы
                if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "fun") == 0)
                {
                    i += 2;
                    current_token = tokens[i];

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
                    else if (strcmp(current_token.value, "void") == 0)
                    {
                        type = TYPE_VOID;
                    }
                    else
                    {
                        type = TYPE_CUSTOM;
                    }

                    Symbol sym = {
                        .kind = KIND_FUNCTION,
                        .details.fnc.return_type = type,
                    };
                    if (type == TYPE_CUSTOM)
                    {
                        snprintf(sym.details.fnc.return_custom_name, MAX_TOKEN_VALUE_LEN, current_token.value);
                    }

                    i++;
                    current_token = tokens[i];
                    snprintf(sym.name, MAX_TOKEN_VALUE_LEN, current_token.value);

                    i++;
                    current_token = tokens[i];

                    int end_bracket_index = where_round_bracket_end(tokens, token_count, i);
                    int param_count = 0;
                    i++;
                    current_token = tokens[i];
                    while (i != end_bracket_index)
                    {
                        if (strcmp(current_token.value, ",") == 0)
                        {
                            i++;
                            current_token = tokens[i];
                            continue;
                        }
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
                        else
                        {
                            type = TYPE_CUSTOM;
                        }
                        sym.details.fnc.param_types[param_count] = type;
                        param_count++;
                        i += 2;
                        current_token = tokens[i];
                    }

                    sym.details.fnc.param_count = param_count;

                    i = end_bracket_index;
                    current_token = tokens[i];

                    bool boolean = scope_add_symbol(scope, sym);
                    if (!boolean)
                    {
                        snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a method class [line: %d, column: %d]", current_token.line, current_token.column);
                        error_count++;
                    }

                    i++;
                    current_token = tokens[i];
                    continue;
                }
                // поля-массивы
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

                    Symbol sym = {
                        .kind = KIND_VARIABLE,
                        .details.var.is_array = true,
                        .details.var.type = type,
                        .details.var.line = current_token.line,
                        .details.var.column = current_token.column,
                    };

                    i++;
                    current_token = tokens[i];
                    snprintf(sym.name, MAX_TOKEN_VALUE_LEN, current_token.value);

                    int array_dimension = 0;
                    while (i + 1 < token_count && tokens[i + 1].type == TOKEN_BRACKET && (strcmp(tokens[i + 1].value, "[") == 0 || strcmp(tokens[i + 1].value, "]") == 0))
                    {
                        if (strcmp(tokens[i + 1].value, "[") == 0)
                        {
                            array_dimension++;
                        }

                        i++;
                        current_token = tokens[i];
                    }
                    sym.details.var.array_dimension = array_dimension;

                    bool boolean = scope_add_symbol(scope, sym);
                    if (!boolean)
                    {
                        snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a variable class [line: %d, column: %d]", current_token.line, current_token.column);
                        error_count++;
                    }

                    i++;
                    current_token = tokens[i];
                    continue;
                }
                //? поля-массивы объектов
                // поля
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
                    bool boolean = scope_add_symbol(scope, sym);
                    if (!boolean)
                    {
                        snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a variable [line: %d, column: %d]", current_token.line, current_token.column);
                        error_count++;
                    }
                    i++;
                    current_token = tokens[i];
                    continue;
                }
                //? поля-объектов
                i++;
                current_token = tokens[i];
            }
            i = end_class_index;
            current_token = tokens[i];

            sym.details.cls.class_scope = scope;

            bool boolean = symbol_table_add(&symbol_table, sym);
            if (!boolean)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a class [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
            continue;
        }
        // функции
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "fun") == 0)
        {
            i += 2;
            current_token = tokens[i];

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
            else if (strcmp(current_token.value, "void") == 0)
            {
                type = TYPE_VOID;
            }
            else
            {
                type = TYPE_CUSTOM;
            }

            Symbol sym = {
                .kind = KIND_FUNCTION,
                .details.fnc.return_type = type,
            };

            if (type == TYPE_CUSTOM)
            {
                snprintf(sym.details.fnc.return_custom_name, MAX_TOKEN_VALUE_LEN, current_token.value);
            }

            i++;
            current_token = tokens[i];

            snprintf(sym.name, MAX_TOKEN_VALUE_LEN, current_token.value);

            i++;
            current_token = tokens[i];

            int end_bracket_index = where_round_bracket_end(tokens, token_count, i);
            int param_count = 0;
            i++;
            current_token = tokens[i];
            while (i != end_bracket_index)
            {
                if (strcmp(current_token.value, ",") == 0)
                {
                    i++;
                    current_token = tokens[i];
                    continue;
                }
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
                else
                {
                    type = TYPE_CUSTOM;
                }
                sym.details.fnc.param_types[param_count] = type;
                param_count++;
                i += 2;
                current_token = tokens[i];
            }

            sym.details.fnc.param_count = param_count;

            i = end_bracket_index;
            current_token = tokens[i];

            bool boolean = symbol_table_add(&symbol_table, sym);
            if (!boolean)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a function [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
            continue;
        }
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
            while (i + 1 < token_count && tokens[i + 1].type == TOKEN_BRACKET && (strcmp(tokens[i + 1].value, "[") == 0 || strcmp(tokens[i + 1].value, "]") == 0))
            {
                if (strcmp(tokens[i + 1].value, "[") == 0)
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
            while (i + 1 < token_count && tokens[i + 1].type == TOKEN_BRACKET && (strcmp(tokens[i + 1].value, "[") == 0 || strcmp(tokens[i + 1].value, "]") == 0))
            {
                if (strcmp(tokens[i + 1].value, "[") == 0)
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
            continue;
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
            }
            continue;
        }
        // новая область видимости
        if (current_token.type == TOKEN_KEYWORD)
        {
            if (strcmp(current_token.value, "for") == 0)
            {
                symbol_table_enter_scope(&symbol_table);

                i++;
                current_token = tokens[i];
                continue;
            }
            else if (strcmp(current_token.value, "while") == 0)
            {
                i++;
                current_token = tokens[i];
                int end_index = where_round_bracket_end(tokens, token_count, i);
                i = end_index;
                current_token = tokens[i];

                symbol_table_enter_scope(&symbol_table);

                i++;
                current_token = tokens[i];
                continue;
            }
            else if (strcmp(current_token.value, "if") == 0)
            {
                i++;
                current_token = tokens[i];
                int end_index = where_round_bracket_end(tokens, token_count, i);
                i = end_index;
                current_token = tokens[i];

                symbol_table_enter_scope(&symbol_table);

                i++;
                current_token = tokens[i];
                continue;
            }
            else if (strcmp(current_token.value, "elseif") == 0)
            {
                i++;
                current_token = tokens[i];
                int end_index = where_round_bracket_end(tokens, token_count, i);
                i = end_index;
                current_token = tokens[i];

                symbol_table_enter_scope(&symbol_table);

                i++;
                current_token = tokens[i];
                continue;
            }
            else if (strcmp(current_token.value, "else") == 0)
            {
                symbol_table_enter_scope(&symbol_table);

                i++;
                current_token = tokens[i];
                continue;
            }
            else if (strcmp(current_token.value, "fun") == 0)
            {
                i++;
                current_token = tokens[i];
                symbol_table_enter_scope(&symbol_table);

                i++;
                current_token = tokens[i];
                continue;
            }
        }
        // возвращение к предыдущей области видимости
        if(current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "}") == 0)
        {
            symbol_table_exit_scope(&symbol_table);

            i++;
            current_token = tokens[i];
            continue;
        }
    }
    return error_count;
}