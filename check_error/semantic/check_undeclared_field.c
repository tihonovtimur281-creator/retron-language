#include "../../compiler.h"

int check_undeclared_field(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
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
                while (i < token_count && !(tokens[i].type == TOKEN_BRACKET && strcmp(tokens[i].value, "(") == 0))
                {
                    i++;
                }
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
        if (current_token.type == TOKEN_IDENTIFIER && tokens[i - 1].type == TOKEN_SYMBOLS && strcmp(tokens[i - 1].value, ".") == 0 && !(tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "(") == 0))
        {
            Symbol *sym_field = NULL;

            if (tokens[i - 2].type == TOKEN_KEYWORD && strcmp(tokens[i - 2].value, "this") == 0)
            {
                Scope *cls_scope = NULL;
                Scope *curr = symbol_table.current_scope;
                while (curr != NULL && curr->parent != NULL)
                {
                    if (curr->parent == symbol_table.global_scope)
                    {
                        for (int k = 0; k < symbol_table.global_scope->symbol_count; k++)
                        {
                            Symbol *s = &symbol_table.global_scope->symbols[k];
                            if (s->kind == KIND_CLASS && s->details.cls.class_scope == curr)
                            {
                                cls_scope = curr;
                                break;
                            }
                        }
                        break;
                    }
                    curr = curr->parent;
                }

                if (cls_scope == NULL)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: 'this' used outside of class [line: %d, column: %d]", tokens[i - 2].line, tokens[i - 2].column);
                    continue;
                }

                for (int k = 0; k < cls_scope->symbol_count; k++)
                {
                    if (strcmp(cls_scope->symbols[k].name, tokens[i].value) == 0)
                    {
                        sym_field = &cls_scope->symbols[k];
                        break;
                    }
                }
            }
            else
            {
                Symbol *sym_object = symbol_table_lookup(&symbol_table, tokens[i - 2].value);
                if (sym_object == NULL)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of undeclared object '%s' [line: %d, column: %d]", tokens[i - 2].value, tokens[i].line, tokens[i].column);
                    continue;
                }

                if (sym_object->kind != KIND_VARIABLE || sym_object->details.var.type != TYPE_CUSTOM)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: '%s' is not an object [line: %d, column: %d]", tokens[i - 2].value, tokens[i].line, tokens[i].column);
                    continue;
                }

                Symbol *sym_class = symbol_table_lookup(&symbol_table, sym_object->details.var.custom_type_name);
                sym_field = symbol_table_lookup_in_class(sym_class, tokens[i].value);
            }

            if (sym_field == NULL || sym_field->kind != KIND_VARIABLE)
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: use of undeclared field of object [line: %d, column: %d]", tokens[i].line, tokens[i].column);
                continue;
            }
        }
    }
    return error_count;
}