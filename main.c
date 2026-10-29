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
    TOKEN_CHAR,
    TOKEN_BRACKET,  /* { } ( ) [ ] */
    TOKEN_OPERATOR, /* + - * / ** == != > < >= <= */
    TOKEN_SYMBOLS   /* , ; */
} TokenType;

typedef struct
{
    TokenType type;
    char value[MAX_TOKEN_VALUE_LEN];
} Token;

int lexer(FILE *file, Token tokens[])
{
    int token_count = 0;
    int char_code;

    while ((char_code = fgetc(file)) != EOF)
    {
        if (isspace(char_code))
        {
            continue;
        }
        // comments
        if (char_code == '#')
        {
            while ((char_code = fgetc(file)) != '\n' && char_code != EOF)
            {
                continue;
            }
        }
        // string
        if (char_code == '"')
        {
            int i = 0;

            tokens[token_count].type = TOKEN_STRING;
            tokens[token_count].value[i] = '"';
            i++;

            while ((char_code = fgetc(file)) != '"' && char_code != EOF && i < MAX_TOKEN_VALUE_LEN - 2)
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
        // char
        if (char_code == '\'')
        {
            int i = 0;
            tokens[token_count].type = TOKEN_CHAR;
            tokens[token_count].value[i] = '\'';
            i++;

            while ((char_code = fgetc(file)) != '\'' && char_code != EOF && i < MAX_TOKEN_VALUE_LEN - 2)
            {
                tokens[token_count].value[i] = char_code;
                i++;
            }

            tokens[token_count].value[i] = '\'';
            i++;
            tokens[token_count].value[i] = '\0';

            token_count++;
            continue;
        }
        // keyword, type, bool(true, false), identifier
        if (isalpha(char_code) || char_code == '_')
        {
            int i = 0;
            tokens[token_count].value[i] = char_code;
            i++;
            while (isalnum((char_code = fgetc(file))) || char_code == '_')
            {
                if (i < MAX_TOKEN_VALUE_LEN - 1)
                {
                    tokens[token_count].value[i] = char_code;
                    i++;
                }
            }
            ungetc(char_code, file);
            tokens[token_count].value[i] = '\0';

            char *word = tokens[token_count].value;
            // keyword
            if (strcmp(word, "if") == 0 || strcmp(word, "elseif") == 0 || strcmp(word, "else") == 0 || strcmp(word, "echo") == 0 || strcmp(word, "input") == 0 || strcmp(word, "for") == 0 || strcmp(word, "while") == 0 || strcmp(word, "class") == 0 || strcmp(word, "new") == 0 || strcmp(word, "return") == 0 || strcmp(word, "continue") == 0 || strcmp(word, "break") == 0)
            {
                tokens[token_count].type = TOKEN_KEYWORD;
            }
            // type
            else if (strcmp(word, "bool") == 0 || strcmp(word, "char") == 0 || strcmp(word, "short") == 0 || strcmp(word, "int") == 0 || strcmp(word, "long") == 0 || strcmp(word, "float") == 0 || strcmp(word, "double") == 0 || strcmp(word, "string") == 0 || strcmp(word, "void") == 0)
            {
                tokens[token_count].type = TOKEN_TYPE;
            }
            // bool lit
            else if (strcmp(word, "true") == 0 || strcmp(word, "false") == 0)
            {
                tokens[token_count].type = TOKEN_BOOL;
            }
            // identifier
            else
            {
                tokens[token_count].type = TOKEN_IDENTIFIER;

                char_code = fgetc(file);
                if (char_code == '[' && (char_code = fgetc(file)) == ']')
                {
                    tokens[token_count].value[i] = ' ';
                    i++;
                    tokens[token_count].value[i] = 'a';
                    i++;
                    tokens[token_count].value[i] = 'r';
                    i++;
                    tokens[token_count].value[i] = 'r';
                    i++;
                    tokens[token_count].value[i] = '\0';
                }
            }

            token_count++;
            continue;
        }
        // digit
        if (isdigit(char_code))
        {
            int i = 0;
            tokens[token_count].type = TOKEN_NUMBER;

            tokens[token_count].value[i] = char_code;
            i++;

            while (isdigit((char_code = fgetc(file))) || char_code == '.')
            {
                if (i < MAX_TOKEN_VALUE_LEN - 1)
                {
                    tokens[token_count].value[i] = char_code;
                    i++;
                }
            }
            tokens[token_count].value[i] == '\0';
            token_count++;
            continue;
        }
        // bracket
        // double operator ** == != <= >=
        // once operator
        // ; ,
    }
}

int main(void)
{

    return 0;
}