#include "../../compiler.h"

// Вспомогательная функция: может ли токен стоять СЛЕВА от бинарного оператора
static bool is_valid_left_operand(Token t)
{
    return t.type == TOKEN_IDENTIFIER || t.type == TOKEN_NUMBER || t.type == TOKEN_STRING || t.type == TOKEN_CHAR || t.type == TOKEN_BOOL || (t.type == TOKEN_BRACKET && (strcmp(t.value, ")") == 0 || strcmp(t.value, "]") == 0));
}

// Вспомогательная функция: может ли токен стоять СПРАВА от оператора (включая унарные и массивы)
static bool is_valid_right_operand(Token t)
{
    return t.type == TOKEN_IDENTIFIER || t.type == TOKEN_NUMBER || t.type == TOKEN_STRING || t.type == TOKEN_CHAR || t.type == TOKEN_BOOL || (t.type == TOKEN_KEYWORD && strcmp(t.value, "new") == 0) || (t.type == TOKEN_BRACKET && (strcmp(t.value, "(") == 0 || strcmp(t.value, "[") == 0)) || (t.type == TOKEN_OPERATOR && (strcmp(t.value, "-") == 0 || strcmp(t.value, "+") == 0 || strcmp(t.value, "!") == 0 || strcmp(t.value, "++") == 0 || strcmp(t.value, "--") == 0));
}

// Проверка: является ли текущая позиция унарным контекстом (начало выражения, после скобки, запятой, return, echo и т.д.)
static bool is_unary_context(Token prev)
{
    return prev.type == TOKEN_OPERATOR || (prev.type == TOKEN_BRACKET && (strcmp(prev.value, "(") == 0 || strcmp(prev.value, "[") == 0 || strcmp(prev.value, "{") == 0)) || (prev.type == TOKEN_SYMBOLS && (strcmp(prev.value, ";") == 0 || strcmp(prev.value, ",") == 0)) || (prev.type == TOKEN_KEYWORD && (strcmp(prev.value, "return") == 0 || strcmp(prev.value, "echo") == 0));
}

int check_expression(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        if (error_count >= MAX_ERRORS)
        {
            break;
        }

        Token current_token = tokens[i];

        if (current_token.type != TOKEN_OPERATOR)
        {
            continue;
        }

        // Проверяем, что оператор не стоит в самом начале или в самом конце файла
        if (i == 0 || i + 1 >= token_count)
        {
            snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: Unexpected operator '%s' at the boundary of file [line: %d, column: %d]", current_token.value, current_token.line, current_token.column);
            error_count++;
            continue;
        }

        Token prev = tokens[i - 1];
        Token next = tokens[i + 1];

        // 1. Обработка инкремента и декремента (++, --)
        if (strcmp(current_token.value, "++") == 0 || strcmp(current_token.value, "--") == 0)
        {
            bool valid_left = (prev.type == TOKEN_IDENTIFIER || (prev.type == TOKEN_BRACKET && strcmp(prev.value, "]") == 0));
            bool valid_right = (next.type == TOKEN_IDENTIFIER || (next.type == TOKEN_BRACKET && strcmp(next.value, "[") == 0));

            if (!valid_left && !valid_right)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: Operator '%s' requires a valid variable operand [line: %d, column: %d]", current_token.value, current_token.line, current_token.column);
                error_count++;
            }
            continue;
        }

        // 2. Обработка логического отрицания (!)
        if (strcmp(current_token.value, "!") == 0)
        {
            if (!is_unary_context(prev) || !is_valid_right_operand(next))
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: Invalid usage of unary operator '!' [line: %d, column: %d]", current_token.value, current_token.line, current_token.column);
                error_count++;
            }
            continue;
        }

        // 3. Обработка оператора присваивания (=)
        if (strcmp(current_token.value, "=") == 0)
        {
            bool valid_target = (prev.type == TOKEN_IDENTIFIER) || (prev.type == TOKEN_BRACKET && strcmp(prev.value, "]") == 0);

            if (!valid_target)
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: The assignment operator can only be used with an identifier or array element [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
            else if (!is_valid_right_operand(next))
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: Invalid right-hand side in assignment [line: %d, column: %d]", current_token.line, current_token.column);
                error_count++;
            }
            continue;
        }

        // 4. Обработка унарного минуса и плюса (-x, +x)
        if ((strcmp(current_token.value, "-") == 0 || strcmp(current_token.value, "+") == 0) && is_unary_context(prev))
        {
            if (!is_valid_right_operand(next))
            {
                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: Invalid operand for unary '%s' [line: %d, column: %d]", current_token.value, current_token.line, current_token.column);
                error_count++;
            }
            continue;
        }

        // 5. Обработка всех остальных бинарных операторов (+, -, *, /, **, ==, !=, <, >, <=, >=, &&, ||)
        if (!is_valid_left_operand(prev) || !is_valid_right_operand(next))
        {
            snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: Invalid operand for operator '%s' [line: %d, column: %d]", current_token.value, current_token.line, current_token.column);
            error_count++;
        }
    }

    return error_count;
}
