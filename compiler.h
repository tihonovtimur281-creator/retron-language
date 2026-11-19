#ifndef COMPILER_H
#define COMPILER_H

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TOKENS 100000
#define MAX_TOKEN_VALUE_LEN 512
#define MAX_CLASSES 1024
#define MAX_ERRORS 1024
#define MAX_ERRORS_VALUE_LEN 512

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

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_VALUE_LEN];
    int line;
    int column;
} Token;

// Глобальные переменные (объявляем как extern, чтобы не было дубликатов при линковке)

// Прототипы функций
int lexer(FILE *file, Token tokens[]);
int check_undefined(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
int check_error_token(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
int check_bracket_imbalance(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
int check_presence_semicolon(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
int check_excessive_semicolon(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
int check_function_declaration(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
int check_class_declaration(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
int check_expression(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
int check_loop(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
int check_condition(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);
int check_io(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count);

int where_round_bracket_end(Token tokens[], int token_count, int index_start_bracket);
int where_figure_bracket_end(Token tokens[], int token_count, int index_start_bracket);

#endif // COMPILER_H