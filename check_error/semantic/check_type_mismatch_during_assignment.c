#include "../../compiler.h"
#include "../../helpers/expression_parser.h"

static bool are_types_compatible(ExprType lhs, ExprType rhs);

int check_type_mismatch_during_assignment(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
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

        // Проверка присваивания '='
        if (current_token.type == TOKEN_OPERATOR && strcmp(current_token.value, "=") == 0)
        {
            int lhs_start = i - 1;
            while (lhs_start > 0)
            {
                Token prev = tokens[lhs_start - 1];
                if ((prev.type == TOKEN_SYMBOLS && strcmp(prev.value, ";") == 0) ||
                    (prev.type == TOKEN_BRACKET && (strcmp(prev.value, "{") == 0 || strcmp(prev.value, "}") == 0 || strcmp(prev.value, "(") == 0)) ||
                    (prev.type == TOKEN_KEYWORD && strcmp(prev.value, "for") == 0))
                {
                    break;
                }
                lhs_start--;
            }

            if (tokens[lhs_start].type == TOKEN_TYPE ||
                (tokens[lhs_start].type == TOKEN_IDENTIFIER && lhs_start + 1 < i && tokens[lhs_start + 1].type == TOKEN_IDENTIFIER))
            {
                lhs_start++; // пропускаем тип
            }

                        ExprType lhs_type;
            // Если это объявление массива вида arr[] = ... или arr1[][] = ...
            if (lhs_start + 2 < i &&
                tokens[lhs_start + 1].type == TOKEN_BRACKET && strcmp(tokens[lhs_start + 1].value, "[") == 0 &&
                tokens[lhs_start + 2].type == TOKEN_BRACKET && strcmp(tokens[lhs_start + 2].value, "]") == 0)
            {
                Symbol *sym = symbol_table_lookup(&symbol_table, tokens[lhs_start].value);
                if (!sym)
                    continue;
                lhs_type.type = sym->details.var.type;
                lhs_type.array_dim = sym->details.var.array_dimension;
                lhs_type.is_error = false;
                snprintf(lhs_type.custom_name, MAX_TOKEN_VALUE_LEN, "%s", sym->details.var.custom_type_name);
            }
            else
            {
                int temp_pos = lhs_start;
                lhs_type = evaluate_expression(tokens, token_count, &temp_pos, errors, &error_count);
            }


            int rhs_pos = i + 1;
            ExprType rhs_type = evaluate_expression(tokens, token_count, &rhs_pos, errors, &error_count);

            if (!are_types_compatible(lhs_type, rhs_type))
            {
                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SemanticError: type mismatch during assignment [line: %d, column: %d]", current_token.line, current_token.column);
            }

            i = rhs_pos - 1;
            continue;
        }
    }
    return error_count;
}

static bool are_types_compatible(ExprType lhs, ExprType rhs)
{
    if (lhs.is_error || rhs.is_error)
        return true;

    if (lhs.array_dim != rhs.array_dim)
        return false;

    if (lhs.array_dim > 0 && rhs.type == TYPE_VOID)
        return true;

    if (lhs.type == rhs.type)
    {
        if (lhs.type == TYPE_CUSTOM)
            return strcmp(lhs.custom_name, rhs.custom_name) == 0;
        return true;
    }

    if (is_integer_type(lhs.type) && is_floating_type(rhs.type))
        return false;

    if (is_numeric_datatype(lhs.type) && is_numeric_datatype(rhs.type))
        return true;

    return false;
}