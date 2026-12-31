#include "./transpile.h"

// унарные ! и -, (), просто токен или литерал, индекс массива, вызов функции, .
void read_atom(Token tokens[], int *pos, int end, const char *curr_cls, char *out, int max_len, ExprInfo *info)
{
    out[0] = '\0';
    info->type = TYPE_VOID;
    info->custom_name[0] = '\0';
    if (*pos >= end)
        return;

    Token t = tokens[*pos];

    // Унарный минус или !
    if (t.type == TOKEN_OPERATOR && (strcmp(t.value, "-") == 0 || strcmp(t.value, "!") == 0))
    {
        (*pos)++;
        char inner[2048];
        read_atom(tokens, pos, end, curr_cls, inner, sizeof(inner), info);
        snprintf(out, max_len, "%s%s", t.value, inner);
        return;
    }

    // Скобки: ( ... )
    if (t.type == TOKEN_BRACKET && strcmp(t.value, "(") == 0)
    {
        int close_p = where_round_bracket_end(tokens, end, *pos);
        char inner[2048];
        int inner_pos = *pos + 1;
        parse_expr_range(tokens, &inner_pos, close_p, curr_cls, inner, sizeof(inner), info);
        snprintf(out, max_len, "(%s)", inner);
        *pos = close_p + 1;
        return;
    }

    // Базовый токен
    (*pos)++;
    snprintf(out, max_len, "%s", t.value);

    if (t.type == TOKEN_STRING)
    {
        info->type = TYPE_STRING;
    }
    else if (t.type == TOKEN_KEYWORD && strcmp(t.value, "this") == 0 && curr_cls)
    {
        info->type = TYPE_CUSTOM;
        snprintf(info->custom_name, sizeof(info->custom_name), "%s", curr_cls);
    }
    else if (t.type == TOKEN_IDENTIFIER)
    {
        Symbol *sym = symbol_table_lookup(&symbol_table, t.value);
        if (sym)
        {
            if (sym->kind == KIND_VARIABLE)
            {
                info->type = sym->details.var.type;
                snprintf(info->custom_name, sizeof(info->custom_name), "%s", sym->details.var.custom_type_name);
            }
            else if (sym->kind == KIND_FUNCTION)
            {
                info->type = sym->details.fnc.return_type;
                snprintf(info->custom_name, sizeof(info->custom_name), "%s", sym->details.fnc.return_custom_name);
            }
        }
    }

    // Хвосты: [индекс], (аргументы), .поле, .метод()
    while (*pos < end)
    {
        Token next = tokens[*pos];

        // 1. Индексация массива: [ ... ]
        if (next.type == TOKEN_BRACKET && strcmp(next.value, "[") == 0)
        {
            (*pos)++;
            char idx[1024];
            ExprInfo dummy;
            parse_expr_range(tokens, pos, end, curr_cls, idx, sizeof(idx), &dummy);
            if (*pos < end && strcmp(tokens[*pos].value, "]") == 0)
                (*pos)++;
            snprintf(out + strlen(out), max_len - strlen(out), "[%s]", idx);
        }
        // 2. Вызов функции: func(a, b)
        else if (next.type == TOKEN_BRACKET && strcmp(next.value, "(") == 0)
        {
            int close_p = where_round_bracket_end(tokens, end, *pos);
            char args[2048] = "";
            int arg_pos = *pos + 1;
            while (arg_pos < close_p)
            {
                char arg[1024];
                ExprInfo dummy;
                parse_expr_range(tokens, &arg_pos, close_p, curr_cls, arg, sizeof(arg), &dummy);
                snprintf(args + strlen(args), sizeof(args) - strlen(args), "%s%s", args[0] ? ", " : "", arg);
                if (arg_pos < close_p && strcmp(tokens[arg_pos].value, ",") == 0)
                    arg_pos++;
            }
            snprintf(out + strlen(out), max_len - strlen(out), "(%s)", args);
            *pos = close_p + 1;
        }
        // 3. Доступ через точку: p.name или p.get_value() или this.name
        else if (next.type == TOKEN_SYMBOLS && strcmp(next.value, ".") == 0 && *pos + 1 < end)
        {
            (*pos)++; // пропускаем '.'
            Token member_tok = tokens[(*pos)++];
            bool is_this = (strcmp(out, "this") == 0);

            // Ищем класс и его поле/метод в таблице символов
            Symbol *cls_sym = (info->type == TYPE_CUSTOM) ? symbol_table_lookup(&symbol_table, info->custom_name) : NULL;
            Symbol *member = symbol_table_lookup_in_class(cls_sym, member_tok.value);

            // Вызов метода
            if (*pos < end && tokens[*pos].type == TOKEN_BRACKET && strcmp(tokens[*pos].value, "(") == 0)
            {
                int close_p = where_round_bracket_end(tokens, end, *pos);
                char args[2048] = "";
                int arg_pos = *pos + 1;
                while (arg_pos < close_p)
                {
                    char arg[1024];
                    ExprInfo dummy;
                    parse_expr_range(tokens, &arg_pos, close_p, curr_cls, arg, sizeof(arg), &dummy);
                    snprintf(args + strlen(args), sizeof(args) - strlen(args), ", %s", arg);
                    if (arg_pos < close_p && strcmp(tokens[arg_pos].value, ",") == 0)
                        arg_pos++;
                }

                char obj_copy[1024];
                snprintf(obj_copy, sizeof(obj_copy), "%s", out);
                if (is_this)
                    snprintf(out, max_len, "this->%s(this%s)", member_tok.value, args);
                else
                    snprintf(out, max_len, "%s.%s(&%s%s)", obj_copy, member_tok.value, obj_copy, args);

                *pos = close_p + 1;

                // Обновляем тип выражения на тип возврата метода
                if (member && member->kind == KIND_FUNCTION)
                {
                    info->type = member->details.fnc.return_type;
                    snprintf(info->custom_name, sizeof(info->custom_name), "%s", member->details.fnc.return_custom_name);
                }
            }
            // Поле объекта (например, p.name)
            else
            {
                snprintf(out + strlen(out), max_len - strlen(out), "%s%s", is_this ? "->" : ".", member_tok.value);

                // Обновляем тип выражения на тип поля (для p.name станет TYPE_STRING)
                if (member && member->kind == KIND_VARIABLE)
                {
                    info->type = member->details.var.type;
                    snprintf(info->custom_name, sizeof(info->custom_name), "%s", member->details.var.custom_type_name);
                }
            }
        }
        else
        {
            break;
        }
    }
}
// / * **
void parse_mul(Token tokens[], int *pos, int end, const char *curr_cls, char *out, int max_len, ExprInfo *info)
{
    read_atom(tokens, pos, end, curr_cls, out, max_len, info);

    while (*pos < end && tokens[*pos].type == TOKEN_OPERATOR)
    {
        const char *op = tokens[*pos].value;
        if (strcmp(op, "**") != 0 && strcmp(op, "*") != 0 && strcmp(op, "/") != 0)
            break;

        (*pos)++;
        char right[2048];
        ExprInfo right_info;
        read_atom(tokens, pos, end, curr_cls, right, sizeof(right), &right_info);

        char left[2048];
        snprintf(left, sizeof(left), "%s", out);

        if (strcmp(op, "**") == 0)
            snprintf(out, max_len, "pow(%s, %s)", left, right);
        else
            snprintf(out, max_len, "%s %s %s", left, op, right);

        info->type = TYPE_DOUBLE;
    }
}
// + и - (включая конкатенацию строк)
static void parse_add(Token tokens[], int *pos, int end, const char *curr_cls, char *out, int max_len, ExprInfo *info)
{
    parse_mul(tokens, pos, end, curr_cls, out, max_len, info);

    while (*pos < end && tokens[*pos].type == TOKEN_OPERATOR)
    {
        const char *op = tokens[*pos].value;
        if (strcmp(op, "+") != 0 && strcmp(op, "-") != 0)
            break;

        (*pos)++;
        char right[2048];
        ExprInfo right_info;
        parse_mul(tokens, pos, end, curr_cls, right, sizeof(right), &right_info);

        char left[2048];
        snprintf(left, sizeof(left), "%s", out);

        if (strcmp(op, "+") == 0 && (info->type == TYPE_STRING || right_info.type == TYPE_STRING))
        {
            snprintf(out, max_len, "stdRetron_sum_strings(%s, %s)", left, right);
            info->type = TYPE_STRING;
        }
        else
        {
            snprintf(out, max_len, "%s %s %s", left, op, right);
            info->type = TYPE_INT;
        }
    }
}

// Сравнения: ==, !=, <, >, <=, >=
static void parse_cmp(Token tokens[], int *pos, int end, const char *curr_cls, char *out, int max_len, ExprInfo *info)
{
    parse_add(tokens, pos, end, curr_cls, out, max_len, info);

    while (*pos < end && tokens[*pos].type == TOKEN_OPERATOR)
    {
        const char *op = tokens[*pos].value;
        if (strcmp(op, "==") != 0 && strcmp(op, "!=") != 0 &&
            strcmp(op, "<") != 0 && strcmp(op, ">") != 0 &&
            strcmp(op, "<=") != 0 && strcmp(op, ">=") != 0)
            break;

        (*pos)++;
        char right[2048];
        ExprInfo right_info;
        parse_add(tokens, pos, end, curr_cls, right, sizeof(right), &right_info);

        char left[2048];
        snprintf(left, sizeof(left), "%s", out);

        if ((strcmp(op, "==") == 0 || strcmp(op, "!=") == 0) && (info->type == TYPE_STRING || right_info.type == TYPE_STRING))
        {
            snprintf(out, max_len, "(strcmp(%s, %s) %s 0)", left, right, op);
        }
        else
        {
            snprintf(out, max_len, "%s %s %s", left, op, right);
        }
        info->type = TYPE_BOOL;
    }
}

// Логические операторы: && и ||
void parse_expr_range(Token tokens[], int *pos, int end, const char *curr_cls, char *out, int max_len, ExprInfo *info)
{
    parse_cmp(tokens, pos, end, curr_cls, out, max_len, info);

    while (*pos < end && tokens[*pos].type == TOKEN_OPERATOR)
    {
        const char *op = tokens[*pos].value;
        if (strcmp(op, "&&") != 0 && strcmp(op, "||") != 0)
            break;

        (*pos)++;
        char right[2048];
        ExprInfo right_info;
        parse_cmp(tokens, pos, end, curr_cls, right, sizeof(right), &right_info);

        char left[2048];
        snprintf(left, sizeof(left), "%s", out);

        snprintf(out, max_len, "%s %s %s", left, op, right);
        info->type = TYPE_BOOL;
    }
}


void transpile_expression(Token tokens[], int expr_start, int expr_end, char *out_expr, int max_len, const char *curr_cls)
{
    out_expr[0] = '\0';
    int pos = expr_start;
    ExprInfo expr_info;
    parse_expr_range(tokens, &pos, expr_end, curr_cls, out_expr, max_len, &expr_info);
}