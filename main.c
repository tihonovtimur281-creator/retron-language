#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <windows.h>
#include <string.h>
#include <math.h>
// #include "./optimizer.c"

typedef enum
{
    token_echo,
    token_input,

    token_for,
    token_while,
    token_if,
    token_elseif,
    token_else,

    token_condition,

    token_leftBracket,        /* ( */
    token_rightBracket,       /* ) */
    token_leftBracketSquare,  /* [ */
    token_rightBracketSquare, /* ] */
    token_leftBracketFigure,  /* { */
    token_rightBracketFigure, /* } */

    token_fun,

    token_short,
    token_int,
    token_long,
    token_char,
    token_float,
    token_double,

    token_shortArray,
    token_intArray,
    token_longArray,
    token_charArray,
    token_floatArray,
    token_doubleArray,

    token_nameVariable,

    token_SEMICOLON, /* ; */
    token_COMMA,     /* , */

    token_asign,         /* = */
    token_operatorMath,  /* + - * / ** */
    token_operatorLogic, /* == != > < >= <= ! */
} TokenType;

typedef struct
{
    TokenType type;
    char value[256];
    int line;
} Token;

int main(void)
{
    

    return 0;
}