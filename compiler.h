#ifndef COMPILER_H
#define COMPILER_H

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

#ifdef _WIN32
    #ifdef RETRON_CORE_EXPORTS
        #define CORE_API __declspec(dllexport)
    #else
        #define CORE_API __declspec(dllimport)
    #endif

    #ifdef RETRON_SYNTAX_EXPORTS
        #define SYNTAX_API __declspec(dllexport)
    #else
        #define SYNTAX_API __declspec(dllimport)
    #endif

    #ifdef RETRON_SEMANTIC_EXPORTS
        #define SEMANTIC_API __declspec(dllexport)
    #else
        #define SEMANTIC_API __declspec(dllimport)
    #endif
#else
    #define CORCORE_API E_API
    #define SYNTAX_API
    #define SEMANTIC_API
#endif

#define MAX_TOKENS 100000
#define MAX_TOKEN_VALUE_LEN 512
#define MAX_CLASSES 1024
#define MAX_ERRORS 8192
#define MAX_ERRORS_VALUE_LEN 512
#define MAX_FUNCTION_PARAM 128
#define MAX_SCOPE_SYMBOL 8192
#define MAX_OUTPUT_STRING 33554432

typedef enum
{
    TOKEN_EOF = 0,
    TOKEN_KEYWORD,
    TOKEN_TYPE,
    TOKEN_IDENTIFIER,
    TOKEN_STRING,
    TOKEN_NUMBER,
    TOKEN_BOOL,
    TOKEN_CHAR,
    TOKEN_BRACKET,
    TOKEN_OPERATOR,
    TOKEN_SYMBOLS,
    TOKEN_UNDEFINED,
    TOKEN_ERROR,
} TokenType;

typedef struct
{
    TokenType type;
    char value[MAX_TOKEN_VALUE_LEN];
    int line;
    int column;
} Token;

// таблица символов

typedef enum
{
    TYPE_CHAR,
    TYPE_SHORT,
    TYPE_INT,
    TYPE_LONG,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_BOOL,
    TYPE_STRING,
    TYPE_VOID,
    TYPE_CUSTOM,
} DataType;

typedef enum
{
    KIND_VARIABLE,
    KIND_FUNCTION,
    KIND_CLASS
} SymbolKind;

typedef struct
{
    DataType type;

    char custom_type_name[MAX_TOKEN_VALUE_LEN];

    int line;
    int column;

    bool is_array;
    int array_dimension;
} VariableInfo;

typedef struct
{
    DataType return_type;

    char return_custom_name[MAX_TOKEN_VALUE_LEN];

    bool is_return_array;
    int return_array_dimension;

    int param_count;
    DataType param_types[MAX_FUNCTION_PARAM];
    char param_custom_names[MAX_FUNCTION_PARAM][MAX_TOKEN_VALUE_LEN];
    int param_array_dims[MAX_FUNCTION_PARAM];
} FunctionInfo;

typedef struct
{
    struct Scope *class_scope;
} ClassInfo;

typedef struct
{
    char name[MAX_TOKEN_VALUE_LEN];
    SymbolKind kind;

    union
    {
        VariableInfo var;
        FunctionInfo fnc;
        ClassInfo cls;
    } details;

} Symbol;

typedef struct Scope
{
    Symbol symbols[MAX_SCOPE_SYMBOL];
    int symbol_count;

    struct Scope *parent;
    struct Scope *children[1024]; // дочерние области (if, for, fun, class)
    int child_count;
    int next_child_idx; // счетчик для повторного обхода в других файлах
} Scope;

typedef struct
{
    struct Scope *global_scope;
    struct Scope *current_scope;
} SymbolTable;

extern SymbolTable symbol_table;

CORE_API void symbol_table_init(SymbolTable *symbol_table);
CORE_API void symbol_table_enter_scope(SymbolTable *table);
CORE_API void symbol_table_exit_scope(SymbolTable *table);
CORE_API bool symbol_table_add(SymbolTable *table, Symbol sym);
CORE_API Symbol *symbol_table_lookup(SymbolTable *table, const char *name);
CORE_API Symbol *symbol_table_lookup_in_class(Symbol *class_sym, const char *field_name);
CORE_API void symbol_table_free(SymbolTable *table);
CORE_API bool scope_add_symbol(Scope *scope, Symbol sym);
CORE_API void symbol_table_reset_traversal(Scope *scope);
CORE_API void symbol_table_step_into_next_child(SymbolTable *table);

// Прототипы функций
CORE_API int lexer(FILE *file, Token tokens[]);

SYNTAX_API int check_undefined(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SYNTAX_API int check_error_token(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SYNTAX_API int check_bracket_imbalance(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SYNTAX_API int check_presence_semicolon(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SYNTAX_API int check_excessive_semicolon(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SYNTAX_API int check_function_declaration(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SYNTAX_API int check_class_declaration(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SYNTAX_API int check_expression(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SYNTAX_API int check_loop(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SYNTAX_API int check_condition(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SYNTAX_API int check_io(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);

SEMANTIC_API int filling_symbol_table(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SEMANTIC_API int check_undeclared_variables(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SEMANTIC_API int check_undeclared_functions(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SEMANTIC_API int check_undeclared_field(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SEMANTIC_API int check_type_mismatch_during_assignment(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SEMANTIC_API int check_character_literal_overflow(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SEMANTIC_API int check_return_type(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SEMANTIC_API int check_function_call_arguments(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SEMANTIC_API int check_code_after_return(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SEMANTIC_API int check_break_and_continue_outside_loop(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
SEMANTIC_API int check_type_in_input(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);

CORE_API int where_round_bracket_end(Token tokens[], int token_count, int index_start_bracket);
CORE_API int where_figure_bracket_end(Token tokens[], int token_count, int index_start_bracket);
CORE_API int where_square_bracket_end(Token tokens[], int token_count, int index_start_bracket);

CORE_API void print_tokens(Token tokens[], int token_count);

static inline DataType get_data_type(const char *val)
{
    if (strcmp(val, "char") == 0)
        return TYPE_CHAR;
    if (strcmp(val, "bool") == 0)
        return TYPE_BOOL;
    if (strcmp(val, "short") == 0)
        return TYPE_SHORT;
    if (strcmp(val, "int") == 0)
        return TYPE_INT;
    if (strcmp(val, "long") == 0)
        return TYPE_LONG;
    if (strcmp(val, "float") == 0)
        return TYPE_FLOAT;
    if (strcmp(val, "double") == 0)
        return TYPE_DOUBLE;
    if (strcmp(val, "string") == 0)
        return TYPE_STRING;
    if (strcmp(val, "void") == 0)
        return TYPE_VOID;
    return TYPE_CUSTOM;
}

#endif // COMPILER_H