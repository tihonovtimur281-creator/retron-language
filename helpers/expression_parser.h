#ifndef EXPRESSION_PARSER_H
#define EXPRESSION_PARSER_H

#include "../compiler.h"

typedef struct
{
    DataType type;
    char custom_name[MAX_TOKEN_VALUE_LEN];
    int array_dim;
    bool is_error;
} ExprType;

typedef struct
{
    Token *tokens;
    int token_count;
    int pos;
    char (*errors)[MAX_ERRORS_VALUE_LEN];
    int *error_count;
} ExprParser;

CORE_API ExprType evaluate_expression(Token tokens[], int token_count, int *current_index,
                             char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int *error_count);

static inline bool is_numeric_datatype(DataType dt)
{
    return dt == TYPE_CHAR || dt == TYPE_SHORT || dt == TYPE_INT ||
           dt == TYPE_LONG || dt == TYPE_FLOAT || dt == TYPE_DOUBLE;
}

static inline bool is_numeric(ExprType t)
{
    if (t.array_dim > 0)
        return false;
    return is_numeric_datatype(t.type);
}

static inline bool is_integer_type(DataType t)
{
    return t == TYPE_CHAR || t == TYPE_SHORT || t == TYPE_INT || t == TYPE_LONG;
}

static inline bool is_floating_type(DataType t)
{
    return t == TYPE_FLOAT || t == TYPE_DOUBLE;
}

static inline DataType promote_numeric(DataType a, DataType b)
{
    if (a == TYPE_DOUBLE || b == TYPE_DOUBLE)
        return TYPE_DOUBLE;
    if (a == TYPE_FLOAT || b == TYPE_FLOAT)
        return TYPE_FLOAT;
    if (a == TYPE_LONG || b == TYPE_LONG)
        return TYPE_LONG;
    return TYPE_INT;
}

static inline ExprType make_error_type(void)
{
    ExprType err = {.type = TYPE_VOID, .array_dim = 0, .is_error = true};
    return err;
}

static inline ExprType make_simple_type(DataType dt)
{
    ExprType res = {.type = dt, .array_dim = 0, .is_error = false};
    return res;
}

#endif // EXPRESSION_PARSER_H
