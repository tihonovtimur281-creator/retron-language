#include "expression_parser.h"

static Token peek(ExprParser *p)
{
    if (p->pos < p->token_count)
        return p->tokens[p->pos];
    Token eof = {.type = TOKEN_EOF};
    return eof;
}

static Token advance(ExprParser *p)
{
    if (p->pos < p->token_count)
        return p->tokens[p->pos++];
    return peek(p);
}

static bool match_op(ExprParser *p, const char *op)
{
    Token t = peek(p);
    if (t.type == TOKEN_OPERATOR && strcmp(t.value, op) == 0)
    {
        p->pos++;
        return true;
    }
    return false;
}

static void add_expr_error(ExprParser *p, Token t, const char *msg)
{
    if (*p->error_count < MAX_ERRORS)
    {
        snprintf(p->errors[(*p->error_count)++], MAX_ERRORS_VALUE_LEN,
                 "SemanticError: %s [line: %d, column: %d]", msg, t.line, t.column);
    }
}

static bool are_arg_types_compatible(FunctionInfo *fnc, int param_idx, ExprType actual)
{
    if (actual.is_error)
        return true;

    int expected_dim = fnc->param_array_dims[param_idx];
    DataType expected_type = fnc->param_types[param_idx];

    if (expected_dim != actual.array_dim)
        return false;

    if (expected_dim > 0 && actual.type == TYPE_VOID)
        return true;

    if (expected_type == actual.type)
    {
        if (expected_type == TYPE_CUSTOM)
            return strcmp(fnc->param_custom_names[param_idx], actual.custom_name) == 0;
        return true;
    }

    if (is_integer_type(expected_type) && is_floating_type(actual.type))
        return false;

    if (is_numeric_datatype(expected_type) && is_numeric_datatype(actual.type))
        return true;

    return false;
}

static ExprType parse_logical_or(ExprParser *p);

static ExprType parse_primary(ExprParser *p)
{
    Token t = advance(p);

    if (t.type == TOKEN_NUMBER)
    {
        return strchr(t.value, '.') ? make_simple_type(TYPE_DOUBLE) : make_simple_type(TYPE_INT);
    }
    if (t.type == TOKEN_STRING)
        return make_simple_type(TYPE_STRING);
    if (t.type == TOKEN_CHAR)
        return make_simple_type(TYPE_CHAR);
    if (t.type == TOKEN_BOOL)
        return make_simple_type(TYPE_BOOL);

    // Литерал массива: [ elem1, elem2, ... ]
    if (t.type == TOKEN_BRACKET && strcmp(t.value, "[") == 0)
    {
        if (peek(p).type == TOKEN_BRACKET && strcmp(peek(p).value, "]") == 0)
        {
            advance(p);
            ExprType res = {.type = TYPE_VOID, .array_dim = 1, .is_error = false};
            return res;
        }

        ExprType first_elem = parse_logical_or(p);
        if (first_elem.is_error)
            return make_error_type();

        while (peek(p).type == TOKEN_SYMBOLS && strcmp(peek(p).value, ",") == 0)
        {
            advance(p);
            ExprType next_elem = parse_logical_or(p);
            if (next_elem.is_error)
                return make_error_type();

            if (first_elem.array_dim != next_elem.array_dim)
            {
                add_expr_error(p, t, "inconsistent array dimensions in array literal");
                return make_error_type();
            }

            if (first_elem.type != next_elem.type)
            {
                if (is_numeric_datatype(first_elem.type) && is_numeric_datatype(next_elem.type))
                {
                    first_elem.type = promote_numeric(first_elem.type, next_elem.type);
                }
                else if (first_elem.type == TYPE_CUSTOM && next_elem.type == TYPE_CUSTOM &&
                         strcmp(first_elem.custom_name, next_elem.custom_name) == 0)
                {
                }
                else
                {
                    add_expr_error(p, t, "mixed types in array literal");
                    return make_error_type();
                }
            }
        }

        Token close = advance(p);
        if (close.type != TOKEN_BRACKET || strcmp(close.value, "]") != 0)
        {
            add_expr_error(p, t, "expected ']'");
            return make_error_type();
        }

        first_elem.array_dim++;
        return first_elem;
    }

    // Скобки: ( expr )
    if (t.type == TOKEN_BRACKET && strcmp(t.value, "(") == 0)
    {
        ExprType inner = parse_logical_or(p);
        Token close = advance(p);
        if (close.type != TOKEN_BRACKET || strcmp(close.value, ")") != 0)
        {
            add_expr_error(p, t, "expected ')'");
            return make_error_type();
        }
        return inner;
    }

    // Ключевое слово this
    if (t.type == TOKEN_KEYWORD && strcmp(t.value, "this") == 0)
    {
        Scope *curr = symbol_table.current_scope;
        while (curr && curr->parent != symbol_table.global_scope)
        {
            curr = curr->parent;
        }
        if (curr)
        {
            for (int k = 0; k < symbol_table.global_scope->symbol_count; k++)
            {
                Symbol *s = &symbol_table.global_scope->symbols[k];
                if (s->kind == KIND_CLASS && s->details.cls.class_scope == curr)
                {
                    ExprType res = {.type = TYPE_CUSTOM, .array_dim = 0, .is_error = false};
                    snprintf(res.custom_name, MAX_TOKEN_VALUE_LEN, "%s", s->name);
                    return res;
                }
            }
        }
        add_expr_error(p, t, "'this' used outside of class");
        return make_error_type();
    }

    // Конструктор: new ClassName(args...)
    if (t.type == TOKEN_KEYWORD && strcmp(t.value, "new") == 0)
    {
        Token cls_tok = advance(p);
        Symbol *sym = symbol_table_lookup(&symbol_table, cls_tok.value);
        if (!sym || sym->kind != KIND_CLASS)
        {
            return make_error_type();
        }

        Symbol *ctor = symbol_table_lookup_in_class(sym, "constructor");
        int arg_idx = 0;
        bool has_type_error = false;

        if (peek(p).type == TOKEN_BRACKET && strcmp(peek(p).value, "(") == 0)
        {
            advance(p); // '('
            while (peek(p).type != TOKEN_EOF && !(peek(p).type == TOKEN_BRACKET && strcmp(peek(p).value, ")") == 0))
            {
                int before_pos = p->pos;
                Token arg_tok = peek(p);
                ExprType arg_type = parse_logical_or(p);

                if (ctor && ctor->kind == KIND_FUNCTION && arg_idx < ctor->details.fnc.param_count)
                {
                    if (!are_arg_types_compatible(&ctor->details.fnc, arg_idx, arg_type))
                    {
                        add_expr_error(p, arg_tok, "argument type mismatch in constructor call");
                        has_type_error = true;
                    }
                }

                arg_idx++;
                if (peek(p).type == TOKEN_SYMBOLS && strcmp(peek(p).value, ",") == 0)
                {
                    advance(p);
                }
                if (p->pos == before_pos)
                {
                    advance(p); // защита от зацикливания
                }
            }
            if (peek(p).type == TOKEN_BRACKET && strcmp(peek(p).value, ")") == 0)
                advance(p); // ')'
        }

        // Вызов без аргументов (arg_idx == 0) разрешён всегда (даже если constructor не объявлен или принимает параметры)
        if (arg_idx > 0)
        {
            if (!ctor || ctor->kind != KIND_FUNCTION)
            {
                add_expr_error(p, cls_tok, "class has no constructor accepting arguments");
                return make_error_type();
            }
            if (arg_idx != ctor->details.fnc.param_count)
            {
                add_expr_error(p, cls_tok, "wrong number of arguments in constructor call");
                return make_error_type();
            }
        }

        if (has_type_error)
            return make_error_type();

        ExprType res = {.type = TYPE_CUSTOM, .array_dim = 0, .is_error = false};
        snprintf(res.custom_name, MAX_TOKEN_VALUE_LEN, "%s", sym->name);
        return res;
    }

    // Идентификатор
    if (t.type == TOKEN_IDENTIFIER)
    {
        Symbol *sym = symbol_table_lookup(&symbol_table, t.value);
        if (!sym)
        {
            return make_error_type();
        }
        if (sym->kind == KIND_VARIABLE)
        {
            ExprType res = {
                .type = sym->details.var.type,
                .array_dim = sym->details.var.is_array ? sym->details.var.array_dimension : 0,
                .is_error = false};
            if (res.type == TYPE_CUSTOM)
            {
                snprintf(res.custom_name, MAX_TOKEN_VALUE_LEN, "%s", sym->details.var.custom_type_name);
            }
            return res;
        }
        if (sym->kind == KIND_FUNCTION)
        {
            ExprType res = {
                .type = sym->details.fnc.return_type,
                .array_dim = sym->details.fnc.is_return_array ? sym->details.fnc.return_array_dimension : 0,
                .is_error = false};
            if (res.type == TYPE_CUSTOM)
            {
                snprintf(res.custom_name, MAX_TOKEN_VALUE_LEN, "%s", sym->details.fnc.return_custom_name);
            }
            return res;
        }
    }

    add_expr_error(p, t, "unexpected token in expression");
    return make_error_type();
}

static ExprType parse_postfix(ExprParser *p)
{
    Token start_tok = peek(p);
    ExprType left = parse_primary(p);
    if (left.is_error)
        return left;

    // Вызов глобальной функции
    if (start_tok.type == TOKEN_IDENTIFIER &&
        peek(p).type == TOKEN_BRACKET && strcmp(peek(p).value, "(") == 0)
    {
        Symbol *func_sym = symbol_table_lookup(&symbol_table, start_tok.value);
        advance(p); // '('
        int arg_idx = 0;
        while (peek(p).type != TOKEN_EOF && !(peek(p).type == TOKEN_BRACKET && strcmp(peek(p).value, ")") == 0))
        {
            int before_pos = p->pos;
            Token arg_tok = peek(p);
            ExprType arg_type = parse_logical_or(p);

            if (func_sym && func_sym->kind == KIND_FUNCTION && arg_idx < func_sym->details.fnc.param_count)
            {
                if (!are_arg_types_compatible(&func_sym->details.fnc, arg_idx, arg_type))
                {
                    add_expr_error(p, arg_tok, "argument type mismatch in function call");
                }
            }
            arg_idx++;
            if (peek(p).type == TOKEN_SYMBOLS && strcmp(peek(p).value, ",") == 0)
            {
                advance(p);
            }
            if (p->pos == before_pos)
            {
                advance(p); // защита от зацикливания
            }
        }
        if (peek(p).type == TOKEN_BRACKET && strcmp(peek(p).value, ")") == 0)
            advance(p); // ')'
        if (func_sym && arg_idx != func_sym->details.fnc.param_count)
        {
            add_expr_error(p, start_tok, "wrong number of arguments in function call");
            return make_error_type();
        }
    }
    // Цикл по цепочке: arr[0].field.method()
    while (true)
    {
        Token next = peek(p);
        // 1. Индексация массива: [ expr ]
        if (next.type == TOKEN_BRACKET && strcmp(next.value, "[") == 0)
        {
            advance(p); // '['
            ExprType idx_type = parse_logical_or(p);
            if (peek(p).type == TOKEN_BRACKET && strcmp(peek(p).value, "]") == 0)
                advance(p); // ']'
            if (left.array_dim <= 0)
            {
                add_expr_error(p, next, "indexing a non-array type");
                return make_error_type();
            }
            if (idx_type.is_error || idx_type.array_dim > 0 || !is_integer_type(idx_type.type))
            {
                add_expr_error(p, next, "array index must be an integer");
                return make_error_type();
            }
            left.array_dim--;
        }
        // 2. Доступ к полю или методу: .member или .method(...)
        else if (next.type == TOKEN_SYMBOLS && strcmp(next.value, ".") == 0)
        {
            advance(p); // '.'
            Token member_tok = advance(p);
            if (left.array_dim > 0 || left.type != TYPE_CUSTOM)
            {
                add_expr_error(p, member_tok, "member access on non-object");
                return make_error_type();
            }
            Symbol *cls_sym = symbol_table_lookup(&symbol_table, left.custom_name);
            Symbol *member = symbol_table_lookup_in_class(cls_sym, member_tok.value);
            if (!member)
            {
                return make_error_type();
            }
            if (peek(p).type == TOKEN_BRACKET && strcmp(peek(p).value, "(") == 0)
            {
                advance(p); // '('
                int arg_idx = 0;
                while (peek(p).type != TOKEN_EOF && !(peek(p).type == TOKEN_BRACKET && strcmp(peek(p).value, ")") == 0))
                {
                    int before_pos = p->pos;
                    Token arg_tok = peek(p);
                    ExprType arg_type = parse_logical_or(p);
                    if (member->kind == KIND_FUNCTION && arg_idx < member->details.fnc.param_count)
                    {
                        if (!are_arg_types_compatible(&member->details.fnc, arg_idx, arg_type))
                        {
                            add_expr_error(p, arg_tok, "argument type mismatch in method call");
                        }
                    }
                    arg_idx++;
                    if (peek(p).type == TOKEN_SYMBOLS && strcmp(peek(p).value, ",") == 0)
                    {
                        advance(p);
                    }
                    if (p->pos == before_pos)
                    {
                        advance(p); // защита от зацикливания
                    }
                }
                if (peek(p).type == TOKEN_BRACKET && strcmp(peek(p).value, ")") == 0)
                    advance(p); // ')'
                if (member->kind != KIND_FUNCTION || arg_idx != member->details.fnc.param_count)
                {
                    add_expr_error(p, member_tok, "invalid method call or argument count");
                    return make_error_type();
                }
                left.type = member->details.fnc.return_type;
                left.array_dim = member->details.fnc.is_return_array ? member->details.fnc.return_array_dimension : 0;
                if (left.type == TYPE_CUSTOM)
                {
                    snprintf(left.custom_name, MAX_TOKEN_VALUE_LEN, "%s", member->details.fnc.return_custom_name);
                }
            }
            else
            {
                if (member->kind != KIND_VARIABLE)
                {
                    return make_error_type();
                }
                left.type = member->details.var.type;
                left.array_dim = member->details.var.is_array ? member->details.var.array_dimension : 0;
                if (left.type == TYPE_CUSTOM)
                {
                    snprintf(left.custom_name, MAX_TOKEN_VALUE_LEN, "%s", member->details.var.custom_type_name);
                }
            }
        }
        else
        {
            break;
        }
    }
    return left;
}
static ExprType parse_unary(ExprParser *p)
{
    Token op = peek(p);
    if (match_op(p, "!"))
    {
        ExprType right = parse_unary(p);
        if (right.is_error)
            return right;
        if (right.type != TYPE_BOOL || right.array_dim > 0)
        {
            add_expr_error(p, op, "operator '!' requires bool operand");
            return make_error_type();
        }
        return make_simple_type(TYPE_BOOL);
    }
    if (match_op(p, "-") || match_op(p, "+"))
    {
        ExprType right = parse_unary(p);
        if (right.is_error)
            return right;
        if (!is_numeric(right))
        {
            add_expr_error(p, op, "unary +/- requires numeric operand");
            return make_error_type();
        }
        return right;
    }
    return parse_postfix(p);
}
static ExprType parse_power(ExprParser *p)
{
    ExprType left = parse_unary(p);
    Token op = peek(p);
    if (match_op(p, "**"))
    {
        ExprType right = parse_power(p);
        if (left.is_error || right.is_error)
            return make_error_type();
        if (!is_numeric(left) || !is_numeric(right))
        {
            add_expr_error(p, op, "operator '**' requires numeric operands");
            return make_error_type();
        }
        return make_simple_type(promote_numeric(left.type, right.type));
    }
    return left;
}

static ExprType parse_multiplicative(ExprParser *p)
{
    ExprType left = parse_power(p);
    while (true)
    {
        Token op = peek(p);
        if (match_op(p, "*") || match_op(p, "/"))
        {
            ExprType right = parse_power(p);
            if (left.is_error || right.is_error)
                return make_error_type();
            if (!is_numeric(left) || !is_numeric(right))
            {
                add_expr_error(p, op, "operators '*' and '/' require numeric operands");
                return make_error_type();
            }
            left = make_simple_type(promote_numeric(left.type, right.type));
        }
        else
            break;
    }
    return left;
}

static ExprType parse_additive(ExprParser *p)
{
    ExprType left = parse_multiplicative(p);
    while (true)
    {
        Token op = peek(p);
        if (match_op(p, "+"))
        {
            ExprType right = parse_multiplicative(p);
            if (left.is_error || right.is_error)
                return make_error_type();
            if (left.type == TYPE_STRING && right.type == TYPE_STRING && left.array_dim == 0 && right.array_dim == 0)
            {
                left = make_simple_type(TYPE_STRING);
            }
            else if (is_numeric(left) && is_numeric(right))
            {
                left = make_simple_type(promote_numeric(left.type, right.type));
            }
            else
            {
                add_expr_error(p, op, "invalid operands for '+'");
                return make_error_type();
            }
        }
        else if (match_op(p, "-"))
        {
            ExprType right = parse_multiplicative(p);
            if (left.is_error || right.is_error)
                return make_error_type();
            if (!is_numeric(left) || !is_numeric(right))
            {
                add_expr_error(p, op, "operator '-' requires numeric operands");
                return make_error_type();
            }
            left = make_simple_type(promote_numeric(left.type, right.type));
        }
        else
            break;
    }
    return left;
}

static ExprType parse_relational(ExprParser *p)
{
    ExprType left = parse_additive(p);
    while (true)
    {
        Token op = peek(p);
        if (match_op(p, "<") || match_op(p, ">") || match_op(p, "<=") || match_op(p, ">="))
        {
            ExprType right = parse_additive(p);
            if (left.is_error || right.is_error)
                return make_error_type();
            if (!is_numeric(left) || !is_numeric(right))
            {
                add_expr_error(p, op, "relational operators require numeric operands");
                return make_error_type();
            }
            left = make_simple_type(TYPE_BOOL);
        }
        else
            break;
    }
    return left;
}
static ExprType parse_equality(ExprParser *p)
{
    ExprType left = parse_relational(p);
    while (true)
    {
        Token op = peek(p);
        if (match_op(p, "==") || match_op(p, "!="))
        {
            ExprType right = parse_relational(p);
            if (left.is_error || right.is_error)
                return make_error_type();
            bool both_num = is_numeric(left) && is_numeric(right);
            bool same_type = (left.type == right.type) && (left.array_dim == right.array_dim) && (left.type != TYPE_CUSTOM || strcmp(left.custom_name, right.custom_name) == 0);
            if (!both_num && !same_type)
            {
                add_expr_error(p, op, "incompatible types for '==' or '!='");
                return make_error_type();
            }
            left = make_simple_type(TYPE_BOOL);
        }
        else
            break;
    }
    return left;
}
static ExprType parse_logical_and(ExprParser *p)
{
    ExprType left = parse_equality(p);
    while (true)
    {
        Token op = peek(p);
        if (match_op(p, "&&"))
        {
            ExprType right = parse_equality(p);
            if (left.is_error || right.is_error)
                return make_error_type();
            if (left.type != TYPE_BOOL || right.type != TYPE_BOOL || left.array_dim > 0 || right.array_dim > 0)
            {
                add_expr_error(p, op, "operator '&&' requires bool operands");
                return make_error_type();
            }
            left = make_simple_type(TYPE_BOOL);
        }
        else
            break;
    }
    return left;
}
static ExprType parse_logical_or(ExprParser *p)
{
    ExprType left = parse_logical_and(p);
    while (true)
    {
        Token op = peek(p);
        if (match_op(p, "||"))
        {
            ExprType right = parse_logical_and(p);
            if (left.is_error || right.is_error)
                return make_error_type();
            if (left.type != TYPE_BOOL || right.type != TYPE_BOOL || left.array_dim > 0 || right.array_dim > 0)
            {
                add_expr_error(p, op, "operator '||' requires bool operands");
                return make_error_type();
            }
            left = make_simple_type(TYPE_BOOL);
        }
        else
            break;
    }
    return left;
}
ExprType evaluate_expression(Token tokens[], int token_count, int *current_index,
                             char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int *error_count)
{
    ExprParser parser = {
        .tokens = tokens,
        .token_count = token_count,
        .pos = *current_index,
        .errors = errors,
        .error_count = error_count};
    ExprType result = parse_logical_or(&parser);
    *current_index = parser.pos;
    return result;
}