#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <windows.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
// #include "./optimizer.c"

#define MAX_TOKENS 100000
#define MAX_TOKEN_VALUE_LEN 256

typedef enum
{
    TOKEN_EOF = 0,
    TOKEN_KEYWORD,    /* echo input if elseif else for while class new return continue break*/
    TOKEN_TYPE,       /* char short int long float double bool string array void */
    TOKEN_IDENTIFIER, /* имя переменной, функции, класса */
    TOKEN_STRING,
    TOKEN_NUMBER,
    TOKEN_BOOL,
    TOKEN_BRACKET,  /* { } ( ) */
    TOKEN_OPERATOR, /* + - * / ** == != > < >= <= */
    TOKEN_SYMBOLS /* , ; */
} TokenType;

typedef struct
{
    TokenType type;
    char value[MAX_TOKEN_VALUE_LEN];
    int line;
} Token;

int lexer(FILE *file, Token tokens[])
{
    int token_count = 0;
    int char_code;

    while ((char_code = fgetc(file)) != EOF)
    {
        if(isspace(char_code))
        {
            continue;
        }
        // comments
        if(char_code == '#')
        {
            while((char_code=fgetc(file)) != '\n' && char_code != EOF)
            {
                continue;
            }
        }
        // string
        if(char_code=='"')
        {
            int i = 0;

            tokens[token_count].type = TOKEN_STRING;
            tokens[token_count].value[i] = '"';
            i++;

            while((char_code=fgetc(file)) != '"' && char_code != EOF && i < MAX_TOKEN_VALUE_LEN - 2)
            {
                tokens[token_count].value[i] = char_code;
                i++;
            }

            tokens[token_count].value[i] = '"';
            i++;
            tokens[token_count].value[i] = '\0';

            token_count++;
            continue;
        }
        // keyword, type, bool(true, false), identifier
        
        // digit
        // bracket
        // double operator ** == != <= >=
        // once operator
    }
}

int main(void)
{

    return 0;
}