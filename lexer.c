#include "compiler.h"

int lexer(FILE *file, Token tokens[])
{
    int token_count = 0;
    int char_code;

    while ((char_code = fgetc(file)) != EOF)
    {
        if (token_count >= MAX_TOKENS - 1)
        {
            break; // Защита от переполнения массива токенов
        }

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
            continue;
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
                if (char_code == '\\')
                {
                    tokens[token_count].value[i] = char_code;
                    i++;
                    char_code = fgetc(file);
                    if (char_code == EOF)
                    {
                        break;
                    }
                    tokens[token_count].value[i] = char_code;
                    i++;
                    continue;
                }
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
                if (char_code == '\\')
                {
                    tokens[token_count].value[i] = char_code;
                    i++;
                    char_code = fgetc(file);
                    if (char_code == EOF)
                    {
                        break;
                    }
                    tokens[token_count].value[i] = char_code;
                    i++;
                    continue;
                }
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
            if (char_code != EOF)
            {
                ungetc(char_code, file);
            }
            tokens[token_count].value[i] = '\0';

            char *word = tokens[token_count].value;
            // keyword
            if (strcmp(word, "if") == 0 || strcmp(word, "elseif") == 0 || strcmp(word, "else") == 0 || strcmp(word, "echo") == 0 || strcmp(word, "input") == 0 || strcmp(word, "for") == 0 || strcmp(word, "while") == 0 || strcmp(word, "class") == 0 || strcmp(word, "new") == 0 || strcmp(word, "return") == 0 || strcmp(word, "continue") == 0 || strcmp(word, "break") == 0 || strcmp(word, "fun") == 0)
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

                // while (true)
                // {
                //     int next_char = fgetc(file);

                //     if (next_char == '[')
                //     {
                //         int next2_char = fgetc(file);
                //         if (next2_char == ']')
                //         {
                //             strcat(tokens[token_count].value, " ?");
                //             continue;
                //         }
                //         else
                //         {
                //             ungetc(next2_char, file);
                //             ungetc(next_char, file);
                //             break;
                //         }
                //     }
                //     else if(next_char == '=')
                //     {
                //         break;
                //     }
                //     else
                //     {
                //         ungetc(next_char, file);
                //         break;
                //     }
                // }

                // if (token_count > 0 && tokens[token_count - 1].type == TOKEN_KEYWORD && strcmp(tokens[token_count - 1].value, "class") == 0)
                // {
                //     if (custom_types_count < MAX_CLASSES)
                //     {
                //         strcpy(custom_types[custom_types_count], word);
                //         custom_types_count++;
                //     }
                // }
                // else if (is_custom_type(word))
                // {
                //     if (tokens[token_count - 1].type == TOKEN_KEYWORD && strcmp(tokens[token_count - 1].value, "new") == 0)
                //     {
                //         tokens[token_count].type = TOKEN_IDENTIFIER;
                //     }
                //     else
                //     {
                //         tokens[token_count].type = TOKEN_TYPE;
                //     }
                // }
            }

            token_count++;
            continue;
        }
        // digit
        if (isdigit(char_code))
        {
            // int i = 0;
            // tokens[token_count].type = TOKEN_NUMBER;

            // tokens[token_count].value[i] = char_code;
            // i++;

            // while (isdigit((char_code = fgetc(file))) || char_code == '.')
            // {
            //     if (i < MAX_TOKEN_VALUE_LEN - 1)
            //     {
            //         tokens[token_count].value[i] = char_code;
            //         i++;
            //     }
            // }

            // ungetc(char_code, file);

            // tokens[token_count].value[i] = '\0';
            // token_count++;
            // continue;
            int i = 0;
            tokens[token_count].type = TOKEN_NUMBER;
            tokens[token_count].value[i++] = char_code;

            bool has_dot = false;
            while (1)
            {
                char_code = fgetc(file);
                if (isdigit(char_code))
                {
                    if (i < MAX_TOKEN_VALUE_LEN - 1)
                        tokens[token_count].value[i++] = char_code;
                }
                else if (char_code == '.' && !has_dot)
                {
                    // Заглядываем вперед: точка валидна только если за ней идет цифра
                    int next = fgetc(file);
                    if (isdigit(next))
                    {
                        has_dot = true;
                        if (i < MAX_TOKEN_VALUE_LEN - 2)
                        {
                            tokens[token_count].value[i++] = '.';
                            tokens[token_count].value[i++] = next;
                        }
                    }
                    else
                    {
                        if (next != EOF)
                        {
                            ungetc(next, file);
                        }
                        if (char_code != EOF)
                        {
                            ungetc(char_code, file);
                        }
                        break;
                    }
                }
                else
                {
                    if (char_code != EOF)
                    {
                        ungetc(char_code, file);
                    }
                    break;
                }
            }
            tokens[token_count].value[i] = '\0';
            token_count++;
            continue;
        }
        // double operator ** == != <= >= -> and once operator
        if (char_code == '*' || char_code == '=' || char_code == '!' || char_code == '<' || char_code == '>' || char_code == '-' || char_code == '+' || char_code == '/' || char_code == '&' || char_code == '|')
        {
            int next_char = fgetc(file);
            bool is_double = false;

            if ((char_code == '*' && next_char == '*') || (char_code == '=' && next_char == '=') || (char_code == '!' && next_char == '=') || (char_code == '>' && next_char == '=') || (char_code == '<' && next_char == '=') || (char_code == '&' && next_char == '&') || (char_code == '|' && next_char == '|') || (char_code == '+' && next_char == '+') || (char_code == '-' && next_char == '-'))
            {
                tokens[token_count].type = TOKEN_OPERATOR;
                tokens[token_count].value[0] = char_code;
                tokens[token_count].value[1] = next_char;
                tokens[token_count].value[2] = '\0';

                is_double = true;
            }
            else if (char_code == '-' && next_char == '>')
            {
                tokens[token_count].type = TOKEN_SYMBOLS;
                tokens[token_count].value[0] = char_code;
                tokens[token_count].value[1] = next_char;
                tokens[token_count].value[2] = '\0';

                is_double = true;
            }

            if (!is_double)
            {
                if (next_char != EOF)
                {
                    ungetc(next_char, file);
                }

                tokens[token_count].type = TOKEN_OPERATOR;
                tokens[token_count].value[0] = char_code;
                tokens[token_count].value[1] = '\0';
            }

            token_count++;
            continue;
        }
        // bracket
        if (char_code == '(' || char_code == ')' || char_code == '[' || char_code == ']' || char_code == '{' || char_code == '}')
        {
            tokens[token_count].type = TOKEN_BRACKET;
            tokens[token_count].value[0] = char_code;
            tokens[token_count].value[1] = '\0';

            token_count++;
            continue;
        }
        // ; ,
        if (char_code == ';' || char_code == ',' || char_code == '.')
        {
            tokens[token_count].type = TOKEN_SYMBOLS;
            tokens[token_count].value[0] = char_code;
            tokens[token_count].value[1] = '\0';

            token_count++;
            continue;
        }
    }
    tokens[token_count].type = TOKEN_EOF;
    strcpy(tokens[token_count].value, "EOF");
    return token_count;
}