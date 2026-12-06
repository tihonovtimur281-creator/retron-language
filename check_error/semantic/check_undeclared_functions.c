#include "../../compiler.h"

int check_undeclared_functions(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    symbol_table.current_scope = symbol_table.global_scope;
    symbol_table_reset_traversal(symbol_table.global_scope);
    bool pending_for_scope = false;

    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];

        if (current_token.type == TOKEN_KEYWORD)
        {
            if (strcmp(current_token.value, "class") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                i += 2; // пропускаем имя класса и {
                continue;
            }
            if (strcmp(current_token.value, "fun") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                i += 4;                                                  // пропускаем ->, тип, имя, (
                i = where_round_bracket_end(tokens, token_count, i) + 1; // пропускаем параметры и {
                continue;
            }
            if (strcmp(current_token.value, "for") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                pending_for_scope = true;
                i++; // '('
                continue;
            }
            if (strcmp(current_token.value, "while") == 0 || strcmp(current_token.value, "if") == 0 || strcmp(current_token.value, "elseif") == 0)
            {
                i++; // (
                int end_cond = where_round_bracket_end(tokens, token_count, i);
                // Проверяем переменные внутри условия
                for (int j = i + 1; j < end_cond; j++)
                {
                    if (tokens[j].type == TOKEN_IDENTIFIER &&
                        !(j > 0 && tokens[j - 1].type == TOKEN_SYMBOLS && strcmp(tokens[j - 1].value, ".") == 0) &&
                        !(j + 1 < token_count && tokens[j + 1].type == TOKEN_BRACKET && strcmp(tokens[j + 1].value, "(") == 0))
                    {
                        if (symbol_table_lookup(&symbol_table, tokens[j].value) == NULL)
                            snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of undeclared variable [line: %d, column: %d]", tokens[j].line, tokens[j].column);
                    }
                }
                i = end_cond + 1; // ) и {
                symbol_table_step_into_next_child(&symbol_table);
                continue;
            }
            if (strcmp(current_token.value, "else") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                i++; // {
                continue;
            }
        }

        if (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "{") == 0)
        {
            if (pending_for_scope)
                pending_for_scope = false;
            else
                symbol_table_step_into_next_child(&symbol_table);
            continue;
        }

        if (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "}") == 0)
        {
            symbol_table_exit_scope(&symbol_table);
            continue;
        }

        // проверка
        if (current_token.type == TOKEN_IDENTIFIER && tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "(") == 0)
        {
            // конструктор
            if (tokens[i - 1].type == TOKEN_KEYWORD && strcmp(tokens[i - 1].value, "new") == 0)
            {
                Symbol *sym = symbol_table_lookup(&symbol_table, tokens[i].value);
                if (sym == NULL)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of undeclared constructor/class [line: %d, column: %d]", current_token.line, current_token.column);
                }
                else if (sym->kind != KIND_CLASS)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of undeclared constructor/class [line: %d, column: %d]", current_token.line, current_token.column);
                }
            }
            // метод
            else if (tokens[i - 1].type == TOKEN_SYMBOLS && strcmp(tokens[i - 1].value, ".") == 0)
            {
                Symbol *sym = symbol_table_lookup(&symbol_table, tokens[i - 2].value);
                Symbol *sym_class = symbol_table_lookup(&symbol_table, sym->details.var.custom_type_name);
                Symbol *sym_method = symbol_table_lookup_in_class(sym_class, tokens[i].value);
                if (sym_method == NULL)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of undeclared method [line: %d, column: %d]", current_token.line, current_token.column);
                }
                else if (sym_method->kind != KIND_FUNCTION)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of undeclared method [line: %d, column: %d]", current_token.line, current_token.column);
                }
            }
            // просто функция
            else
            {
                Symbol *sym = symbol_table_lookup(&symbol_table, current_token.value);
                if (sym == NULL)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of undeclared function [line: %d, column: %d]", current_token.line, current_token.column);
                }
                else if (sym->kind != KIND_FUNCTION)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of undeclared function [line: %d, column: %d]", current_token.line, current_token.column);
                }
            }
        }
    }
    return error_count;
}