#include "../../compiler.h"

int filling_symbol_table(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    symbol_table_init(&symbol_table);
    bool pending_for_scope = false;

    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];

        // класс
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "class") == 0)
        {
            i++;
            Token class_name_tok = tokens[i];

            Symbol cls_sym = {.kind = KIND_CLASS};
            snprintf(cls_sym.name, MAX_TOKEN_VALUE_LEN, "%s", class_name_tok.value);

            symbol_table_enter_scope(&symbol_table);
            cls_sym.details.cls.class_scope = symbol_table.current_scope;

            if (!scope_add_symbol(symbol_table.current_scope->parent, cls_sym))
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a class [line: %d, column: %d]", class_name_tok.line, class_name_tok.column);
            }

            i++; // пропускаем '{'
            continue;
        }

        // функция или метод
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "fun") == 0)
        {
            i += 2; // 'fun' и '->'
            DataType ret_type = get_data_type(tokens[i].value);

            Symbol fnc_sym = {
                .kind = KIND_FUNCTION,
                .details.fnc.return_type = ret_type,
                .details.fnc.is_return_array = false,
                .details.fnc.return_array_dimension = 0};

            if (ret_type == TYPE_CUSTOM)
                snprintf(fnc_sym.details.fnc.return_custom_name, MAX_TOKEN_VALUE_LEN, "%s", tokens[i].value);

            i++; // переходим за тип возврата
            int ret_dim = 0;

            // Квадратные скобки только после типа: fun -> int[] foo()
            while (i + 1 < token_count && tokens[i].type == TOKEN_BRACKET && strcmp(tokens[i].value, "[") == 0 && tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "]") == 0)
            {
                ret_dim++;
                i += 2;
            }

            if (ret_dim > 0)
            {
                fnc_sym.details.fnc.is_return_array = true;
                fnc_sym.details.fnc.return_array_dimension = ret_dim;
            }

            Token func_name_tok = tokens[i];
            snprintf(fnc_sym.name, MAX_TOKEN_VALUE_LEN, "%s", func_name_tok.value);

            i++; // '('
            int end_bracket_index = where_round_bracket_end(tokens, token_count, i);
            int param_count = 0;

            symbol_table_enter_scope(&symbol_table);

            i++;
            while (i < end_bracket_index)
            {
                if (strcmp(tokens[i].value, ",") == 0)
                {
                    i++;
                    continue;
                }

                DataType p_type = get_data_type(tokens[i].value);
                int current_param_idx = param_count++;

                fnc_sym.details.fnc.param_types[current_param_idx] = p_type;
                fnc_sym.details.fnc.param_custom_names[current_param_idx][0] = '\0';
                fnc_sym.details.fnc.param_array_dims[current_param_idx] = 0;

                if (p_type == TYPE_CUSTOM)
                {
                    snprintf(fnc_sym.details.fnc.param_custom_names[current_param_idx], MAX_TOKEN_VALUE_LEN, "%s", tokens[i].value);
                }

                Symbol param_sym = {
                    .kind = KIND_VARIABLE,
                    .details.var.is_array = false,
                    .details.var.array_dimension = 0,
                    .details.var.type = p_type,
                    .details.var.line = tokens[i + 1].line,
                    .details.var.column = tokens[i + 1].column};
                if (p_type == TYPE_CUSTOM)
                    snprintf(param_sym.details.var.custom_type_name, MAX_TOKEN_VALUE_LEN, "%s", tokens[i].value);
                snprintf(param_sym.name, MAX_TOKEN_VALUE_LEN, "%s", tokens[i + 1].value);

                i += 2;

                int param_dim = 0;
                while (i + 1 < end_bracket_index && tokens[i].type == TOKEN_BRACKET && strcmp(tokens[i].value, "[") == 0 && tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "]") == 0)
                {
                    param_dim++;
                    i += 2;
                }
                if (param_dim > 0)
                {
                    param_sym.details.var.is_array = true;
                    param_sym.details.var.array_dimension = param_dim;
                    fnc_sym.details.fnc.param_array_dims[current_param_idx] = param_dim;
                }

                if (!symbol_table_add(&symbol_table, param_sym))
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of parameter [line: %d, column: %d]", param_sym.details.var.line, param_sym.details.var.column);
            }
            fnc_sym.details.fnc.param_count = param_count;

            if (!scope_add_symbol(symbol_table.current_scope->parent, fnc_sym))
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a function [line: %d, column: %d]", func_name_tok.line, func_name_tok.column);

            i = end_bracket_index + 1; // пропускаем ')' и '{'
            continue;
        }

        // массивы
        if (current_token.type == TOKEN_TYPE && i + 2 < token_count && tokens[i + 1].type == TOKEN_IDENTIFIER && tokens[i + 2].type == TOKEN_BRACKET && strcmp(tokens[i + 2].value, "[") == 0)
        {
            DataType type = get_data_type(current_token.value);
            i++;
            Token var_tok = tokens[i];

            Symbol sym = {
                .kind = KIND_VARIABLE,
                .details.var.is_array = true,
                .details.var.line = var_tok.line,
                .details.var.column = var_tok.column,
                .details.var.type = type,
            };
            snprintf(sym.name, MAX_TOKEN_VALUE_LEN, "%s", var_tok.value);

            int array_dimension = 0;
            while (i + 1 < token_count && tokens[i + 1].type == TOKEN_BRACKET && (strcmp(tokens[i + 1].value, "[") == 0 || strcmp(tokens[i + 1].value, "]") == 0))
            {
                if (strcmp(tokens[i + 1].value, "[") == 0)
                {
                    array_dimension++;
                }
                i++;
            }
            sym.details.var.array_dimension = array_dimension;

            if (!symbol_table_add(&symbol_table, sym))
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a variable [line: %d, column: %d]", var_tok.line, var_tok.column);
            }
            continue;
        }

        // массив объектов
        if (current_token.type == TOKEN_IDENTIFIER && i + 2 < token_count && tokens[i + 1].type == TOKEN_IDENTIFIER && tokens[i + 2].type == TOKEN_BRACKET && strcmp(tokens[i + 2].value, "[") == 0)
        {
            Symbol *type = symbol_table_lookup(&symbol_table, current_token.value);
            if (type == NULL || type->kind != KIND_CLASS)
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of an undeclared type [line: %d, column: %d]", current_token.line, current_token.column);
                i++;
                continue;
            }

            i++;
            Token var_tok = tokens[i];

            Symbol sym = {
                .kind = KIND_VARIABLE,
                .details.var.is_array = true,
                .details.var.line = var_tok.line,
                .details.var.column = var_tok.column,
                .details.var.type = TYPE_CUSTOM};
            snprintf(sym.name, MAX_TOKEN_VALUE_LEN, "%s", var_tok.value);
            snprintf(sym.details.var.custom_type_name, MAX_TOKEN_VALUE_LEN, "%s", current_token.value);

            int array_dimension = 0;
            while (i + 1 < token_count && tokens[i + 1].type == TOKEN_BRACKET && (strcmp(tokens[i + 1].value, "[") == 0 || strcmp(tokens[i + 1].value, "]") == 0))
            {
                if (strcmp(tokens[i + 1].value, "[") == 0)
                {
                    array_dimension++;
                }
                i++;
            }
            sym.details.var.array_dimension = array_dimension;

            if (!symbol_table_add(&symbol_table, sym))
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a variable [line: %d, column: %d]", var_tok.line, var_tok.column);
            }
            continue;
        }

        // переменная
        if (current_token.type == TOKEN_TYPE)
        {
            DataType type = get_data_type(current_token.value);
            i++;
            Token var_tok = tokens[i];

            Symbol sym = {
                .kind = KIND_VARIABLE,
                .details.var.is_array = false,
                .details.var.line = var_tok.line,
                .details.var.column = var_tok.column,
                .details.var.type = type};
            snprintf(sym.name, MAX_TOKEN_VALUE_LEN, "%s", var_tok.value);

            if (!symbol_table_add(&symbol_table, sym))
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a variable [line: %d, column: %d]", var_tok.line, var_tok.column);
            }
            continue;
        }

        // объекты
        if (current_token.type == TOKEN_IDENTIFIER && i + 1 < token_count && tokens[i + 1].type == TOKEN_IDENTIFIER)
        {
            Symbol *type = symbol_table_lookup(&symbol_table, current_token.value);
            if (type == NULL || type->kind != KIND_CLASS)
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of an undeclared type [line: %d, column: %d]", current_token.line, current_token.column);
                i++;
                continue;
            }

            i++;
            Token var_tok = tokens[i];

            Symbol sym = {
                .kind = KIND_VARIABLE,
                .details.var.is_array = false,
                .details.var.line = var_tok.line,
                .details.var.column = var_tok.column,
                .details.var.type = TYPE_CUSTOM};
            snprintf(sym.name, MAX_TOKEN_VALUE_LEN, "%s", var_tok.value);
            snprintf(sym.details.var.custom_type_name, MAX_TOKEN_VALUE_LEN, "%s", current_token.value);
            if (!symbol_table_add(&symbol_table, sym))
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: re-declaration of a variable [line: %d, column: %d]", var_tok.line, var_tok.column);
            }
            continue;
        }
        // 7. Вход в блоки for / while / if / elseif / else
        if (current_token.type == TOKEN_KEYWORD)
        {
            if (strcmp(current_token.value, "for") == 0)
            {
                symbol_table_enter_scope(&symbol_table);
                pending_for_scope = true;
                i++;
                continue;
            }
            if (strcmp(current_token.value, "while") == 0 || strcmp(current_token.value, "if") == 0 || strcmp(current_token.value, "elseif") == 0)
            {
                i++;
                i = where_round_bracket_end(tokens, token_count, i) + 1;
                symbol_table_enter_scope(&symbol_table);
                continue;
            }
            if (strcmp(current_token.value, "else") == 0)
            {
                i++;
                symbol_table_enter_scope(&symbol_table);
                continue;
            }
        }
        if (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "{") == 0)
        {
            if (pending_for_scope)
                pending_for_scope = false;
            else
                symbol_table_enter_scope(&symbol_table);
            continue;
        }
        // Выход из любой области видимости
        if (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "}") == 0)
        {
            symbol_table_exit_scope(&symbol_table);
            continue;
        }
    }
    return error_count;
}