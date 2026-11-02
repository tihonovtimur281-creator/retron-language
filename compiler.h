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
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_VALUE_LEN];
} Token;

// Глобальные переменные (объявляем как extern, чтобы не было дубликатов при линковке)
extern char custom_types[MAX_CLASSES][MAX_TOKEN_VALUE_LEN];
extern int custom_types_count;

// Прототипы функций
bool is_custom_type(const char *word);
int lexer(FILE *file, Token tokens[]);

#endif // COMPILER_H