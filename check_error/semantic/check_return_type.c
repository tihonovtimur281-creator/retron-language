#include "../../compiler.h"
#include "../../helpers/expression_parser.h"

static bool are_return_types_compatible(ExprType expected, ExprType actual)
{
    if (expected.is_error || actual.is_error)
        return true;

    if (expected.array_dim != actual.array_dim)
        return false;

    if (expected.array_dim > 0 && actual.type == TYPE_VOID)
        return true;

    if (expected.type == actual.type)
    {
        if (expected.type == TYPE_CUSTOM)
            return strcmp(expected.custom_name, actual.custom_name) == 0;
        return true;
    }

    if (is_integer_type(expected.type) && is_floating_type(actual.type))
        return false;

    if (is_numeric_datatype(expected.type) && is_numeric_datatype(actual.type))
        return true;

    return false;
}

// Рекурсивно проверяет, гарантирует ли блок от open_brace_idx до закрывающей '}' выход через return
static bool block_always_returns(Token tokens[], int token_count, int open_brace_idx)
{
    int close_brace_idx = where_figure_bracket_end(tokens, token_count, open_brace_idx);
    if (close_brace_idx < 0 || close_brace_idx >= token_count)
        return false;

    for (int i = open_brace_idx + 1; i < close_brace_idx; i++)
    {
        Token t = tokens[i];

        // 1. Встретили return на текущем уровне блока
        if (t.type == TOKEN_KEYWORD && strcmp(t.value, "return") == 0)
        {
            return true;
        }

        // 2. Цепочка if (...) { ... } [elseif (...) { ... }]* [else { ... }]
        if (t.type == TOKEN_KEYWORD && strcmp(t.value, "if") == 0)
        {
            int cond_open = i + 1;
            int cond_close = where_round_bracket_end(tokens, token_count, cond_open);
            int if_body_open = cond_close + 1;
            int if_body_close = where_figure_bracket_end(tokens, token_count, if_body_open);

            bool all_branches_return = block_always_returns(tokens, token_count, if_body_open);
            bool has_else = false;

            int cursor = if_body_close + 1;
            while (cursor < close_brace_idx && tokens[cursor].type == TOKEN_KEYWORD)
            {
                if (strcmp(tokens[cursor].value, "elseif") == 0)
                {
                    int elif_cond_open = cursor + 1;
                    int elif_cond_close = where_round_bracket_end(tokens, token_count, elif_cond_open);
                    int elif_body_open = elif_cond_close + 1;
                    int elif_body_close = where_figure_bracket_end(tokens, token_count, elif_body_open);

                    if (!block_always_returns(tokens, token_count, elif_body_open))
                    {
                        all_branches_return = false;
                    }
                    cursor = elif_body_close + 1;
                }
                else if (strcmp(tokens[cursor].value, "else") == 0)
                {
                    has_else = true;
                    int else_body_open = cursor + 1;
                    int else_body_close = where_figure_bracket_end(tokens, token_count, else_body_open);

                    if (!block_always_returns(tokens, token_count, else_body_open))
                    {
                        all_branches_return = false;
                    }
                    cursor = else_body_close + 1;
                    break;
                }
                else
                {
                    break;
                }
            }

            if (has_else && all_branches_return)
            {
                return true;
            }

            i = cursor - 1;
            continue;
        }

        // 3. Циклы for / while не гарантируют выполнение тела, просто перепрыгиваем их тело
        if (t.type == TOKEN_KEYWORD && (strcmp(t.value, "for") == 0 || strcmp(t.value, "while") == 0))
        {
            int cond_open = i + 1;
            int cond_close = where_round_bracket_end(tokens, token_count, cond_open);
            int loop_body_open = cond_close + 1;
            int loop_body_close = where_figure_bracket_end(tokens, token_count, loop_body_open);

            i = loop_body_close;
            continue;
        }

        // 4. Обычный вложенный блок { ... }
        if (t.type == TOKEN_BRACKET && strcmp(t.value, "{") == 0)
        {
            if (block_always_returns(tokens, token_count, i))
            {
                return true;
            }
            i = where_figure_bracket_end(tokens, token_count, i);
            continue;
        }
    }

    return false;
}

int check_return_type(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    symbol_table.current_scope = symbol_table.global_scope;
    symbol_table_reset_traversal(symbol_table.global_scope);

    bool pending_for_scope = false;
    Symbol *current_function = NULL;
    Token current_func_tok = {0};
    int function_brace_depth = 0;
    bool inside_class = false;

    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];

        if (current_token.type == TOKEN_KEYWORD)
        {
            if (strcmp(current_token.value, "class") == 0)
            {
                symbol_table_step_into_next_child(&symbol_table);
                inside_class = true;
                i += 2; // пропускаем имя класса и '{'
                continue;
            }
            if (strcmp(current_token.value, "fun") == 0)
            {
                int name_idx = i + 3;
                while (name_idx + 1 < token_count && tokens[name_idx].type == TOKEN_BRACKET && strcmp(tokens[name_idx].value, "[") == 0 && tokens[name_idx + 1].type == TOKEN_BRACKET && strcmp(tokens[name_idx + 1].value, "]") == 0)
                {
                    name_idx += 2;
                }

                current_func_tok = tokens[name_idx];
                if (inside_class)
                {
                    for (int k = 0; k < symbol_table.current_scope->symbol_count; k++)
                    {
                        if (strcmp(symbol_table.current_scope->symbols[k].name, current_func_tok.value) == 0)
                        {
                            current_function = &symbol_table.current_scope->symbols[k];
                            break;
                        }
                    }
                }
                else
                {
                    current_function = symbol_table_lookup(&symbol_table, current_func_tok.value);
                }

                symbol_table_step_into_next_child(&symbol_table);
                function_brace_depth = 1;

                int open_paren_idx = name_idx + 1;
                int close_paren_idx = where_round_bracket_end(tokens, token_count, open_paren_idx);
                int body_open_brace_idx = close_paren_idx + 1;

                // Проверка обязательного return для не-void функций по всем веткам выполнения
                if (current_function != NULL && current_function->details.fnc.return_type != TYPE_VOID)
                {
                    if (!block_always_returns(tokens, token_count, body_open_brace_idx))
                    {
                        if (error_count < MAX_ERRORS)
                        {
                            snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: non-void function '%s' does not return a value on all control paths [line: %d, column: %d]", current_function->name, current_func_tok.line, current_func_tok.column);
                        }
                    }
                }

                i = body_open_brace_idx; // пропускаем заголовок до '{' включительно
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
                i++; // '('
                int end_cond = where_round_bracket_end(tokens, token_count, i);
                i = end_cond + 1; // ')' и '{'
                if (current_function != NULL)
                    function_brace_depth++;
                symbol_table_step_into_next_child(&symbol_table);
                continue;
            }
            if (strcmp(current_token.value, "else") == 0)
            {
                if (current_function != NULL)
                    function_brace_depth++;
                symbol_table_step_into_next_child(&symbol_table);
                i++; // '{'
                continue;
            }

            // Проверка самого оператора return и совместимости типов
            if (strcmp(current_token.value, "return") == 0)
            {
                if (current_function == NULL)
                {
                    if (error_count < MAX_ERRORS)
                    {
                        snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: 'return' statement outside of function [line: %d, column: %d]", current_token.line, current_token.column);
                    }
                    continue;
                }

                ExprType expected_type = {
                    .type = current_function->details.fnc.return_type,
                    .array_dim = current_function->details.fnc.is_return_array ? current_function->details.fnc.return_array_dimension : 0,
                    .is_error = false};
                if (expected_type.type == TYPE_CUSTOM)
                {
                    snprintf(expected_type.custom_name, MAX_TOKEN_VALUE_LEN, "%s", current_function->details.fnc.return_custom_name);
                }

                // Пустой return;
                if (i + 1 < token_count && tokens[i + 1].type == TOKEN_SYMBOLS && strcmp(tokens[i + 1].value, ";") == 0)
                {
                    if (expected_type.type != TYPE_VOID)
                    {
                        if (error_count < MAX_ERRORS)
                        {
                            snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: non-void function '%s' must return a value [line: %d, column: %d]", current_function->name, current_token.line, current_token.column);
                        }
                    }
                    continue;
                }
                // return <выражение>;
                if (expected_type.type == TYPE_VOID)
                {
                    if (error_count < MAX_ERRORS)
                    {
                        snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: void function '%s' cannot return a value [line: %d, column: %d]", current_function->name, current_token.line, current_token.column);
                    }
                    continue;
                }
                int expr_pos = i + 1;
                ExprType actual_type = evaluate_expression(tokens, token_count, &expr_pos, errors, &error_count);
                if (!are_return_types_compatible(expected_type, actual_type))
                {
                    if (error_count < MAX_ERRORS)
                    {
                        snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: return type mismatch in function '%s' [line: %d, column: %d]", current_function->name, current_token.line, current_token.column);
                    }
                }
                i = expr_pos - 1;
                continue;
            }
        }
        if (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "{") == 0)
        {
            if (current_function != NULL)
                function_brace_depth++;
            if (pending_for_scope)
                pending_for_scope = false;
            else
                symbol_table_step_into_next_child(&symbol_table);
            continue;
        }
        if (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "}") == 0)
        {
            symbol_table_exit_scope(&symbol_table);
            if (current_function != NULL)
            {
                function_brace_depth--;
                if (function_brace_depth == 0)
                {
                    current_function = NULL;
                }
            }
            else if (inside_class && symbol_table.current_scope == symbol_table.global_scope)
            {
                inside_class = false;
            }
            continue;
        }
    }
    return error_count;
}