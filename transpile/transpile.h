#ifndef TRANSPILE_H
#define TRANSPILE_H

#include "../compiler.h"

#ifdef _WIN32
#ifdef RETRON_TRANSPILE_EXPORTS
#define TRANSPILE_API __declspec(dllexport)
#else
#define TRANSPILE_API __declspec(dllimport)
#endif
#else
#define TRANSPILE_API
#endif

typedef struct
{
    DataType type;
    char custom_name[MAX_TOKEN_VALUE_LEN];
} ExprInfo;

TRANSPILE_API void transpile(Token tokens[], int token_count, char output_string[MAX_OUTPUT_STRING]);

TRANSPILE_API void parse_expr_range(Token tokens[], int *pos, int end, const char *curr_cls, char *out, int max_len, ExprInfo *info);
TRANSPILE_API void read_atom(Token tokens[], int *pos, int end, const char *curr_cls, char *out, int max_len, ExprInfo *info);
TRANSPILE_API void parse_mul(Token tokens[], int *pos, int end, const char *curr_cls, char *out, int max_len, ExprInfo *info);
TRANSPILE_API void transpile_expression(Token tokens[], int expr_start, int expr_end, char *out_expr, int max_len, const char *curr_cls);

TRANSPILE_API void transpile_array_init(Token tokens[], int open_br, int close_br, const char *target_expr, const char *c_base_type, int rem_dims, const char *curr_cls, char *out_buf);

#endif // TRANSPILE_H
