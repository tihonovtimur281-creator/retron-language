#include "compiler.h"

int lexer(FILE *file, Token tokens[])
{
    int current_line = 1;
    int current_column = 1;

    int token_count = 0;
    int char_code;

    while ((char_code = fgetc(file)) != EOF)
    {
        if (token_count >= MAX_TOKENS - 1)
        {
            break;
        }

        if (char_code == '\n')
        {
            current_line++;
            current_column = 1;
            continue;
        }
        if (isspace(char_code))
        {
            current_column++;
            continue;
        }

        int start_line = current_line;
        int start_column = current_column;

        current_column++;

        // comments
        if (char_code == '#')
        {
            while ((char_code = fgetc(file)) != '\n' && char_code != EOF)
            {
            }
            current_line++;
            current_column = 1;
            continue;
        }
        // string
        if (char_code == '"')
        {
            int i = 0;
            tokens[token_count].type = TOKEN_STRING;
            tokens[token_count].value[i] = '"';
            tokens[token_count].line = start_line;
            tokens[token_count].column = start_column;
            i++;

            bool closed = false;
            current_column++;

            while (i < MAX_TOKEN_VALUE_LEN - 2)
            {
                char_code = fgetc(file);
                if (char_code == EOF)
                {
                    break;
                }
                current_column++;

                if (char_code == '\\')
                {
                    tokens[token_count].value[i] = '\\';
                    i++;
                    char_code = fgetc(file);

                    if (char_code == EOF)
                    {
                        break;
                    }
                    current_column++;

                    if (char_code == '\n')
                    {
                        current_line++;
                        current_column = 1;
                    }
                    tokens[token_count].value[i++] = char_code;
                }
                else if (char_code == '"')
                {
                    closed = true;
                    break;
                }
                else
                {
                    if (char_code == '\n')
                    {
                        current_line++;
                        current_column = 1;
                    }
                    tokens[token_count].value[i] = char_code;
                    i++;
                }
            }

            if (!closed)
            {
                tokens[token_count].type = TOKEN_ERROR;
                snprintf(tokens[token_count].value, MAX_TOKEN_VALUE_LEN, "[line: %d, column: %d] unclosed double quote", tokens[token_count].line, tokens[token_count].column);
            }
            else
            {
                tokens[token_count].value[i] = '"';
                i++;
                tokens[token_count].value[i] = '\0';
            }

            token_count++;
            continue;
        }
        // char
        if (char_code == '\'')
        {
            int i = 0;
            tokens[token_count].type = TOKEN_CHAR;
            tokens[token_count].value[i] = '\'';
            tokens[token_count].line = start_line;
            tokens[token_count].column = start_column;
            i++;

            bool closed = false;
            current_column++;

            while (i < MAX_TOKEN_VALUE_LEN - 2)
            {
                char_code = fgetc(file);
                if (char_code == EOF)
                {
                    break;
                }
                current_column++;

                if (char_code == '\\')
                {
                    tokens[token_count].value[i] = '\\';
                    i++;
                    char_code = fgetc(file);
                    if (char_code == EOF)
                    {
                        break;
                    }
                    current_column++;

                    if (char_code == '\n')
                    {
                        current_line++;
                        current_column = 1;
                    }
                    tokens[token_count].value[i++] = char_code;
                }
                else if (char_code == '\'')
                {
                    closed = true;
                    break;
                }
                else
                {
                    if (char_code == '\n')
                    {
                        current_line++;
                        current_column = 1;
                    }
                    tokens[token_count].value[i] = char_code;
                    i++;
                }
            }

            if (!closed)
            {
                tokens[token_count].type = TOKEN_ERROR;
                snprintf(tokens[token_count].value, MAX_TOKEN_VALUE_LEN, "[line: %d, column: %d] unclosed quote", tokens[token_count].line, tokens[token_count].column);
            }
            else
            {
                tokens[token_count].value[i] = '\'';
                i++;
                tokens[token_count].value[i] = '\0';
            }

            token_count++;
            continue;
        }
        // keyword, type, bool(true, false), identifier
        if (isalpha(char_code) || char_code == '_')
        {
            int i = 0;
            tokens[token_count].value[i] = char_code;
            tokens[token_count].line = start_line;
            tokens[token_count].column = start_column;
            i++;
            current_column++;

            while (isalnum((char_code = fgetc(file))) || char_code == '_')
            {
                current_column++;
                if (i < MAX_TOKEN_VALUE_LEN - 1)
                {
                    tokens[token_count].value[i] = char_code;
                    i++;
                }
            }
            if (char_code != EOF)
            {
                ungetc(char_code, file);
                current_column--;
            }
            tokens[token_count].value[i] = '\0';

            char *word = tokens[token_count].value;
            // keyword
            if (strcmp(word, "if") == 0 || strcmp(word, "elseif") == 0 || strcmp(word, "else") == 0 || strcmp(word, "echo") == 0 || strcmp(word, "input") == 0 || strcmp(word, "for") == 0 || strcmp(word, "while") == 0 || strcmp(word, "class") == 0 || strcmp(word, "new") == 0 || strcmp(word, "return") == 0 || strcmp(word, "continue") == 0 || strcmp(word, "break") == 0 || strcmp(word, "fun") == 0 | strcmp(word, "this") == 0)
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
            tokens[token_count].line = start_line;
            tokens[token_count].column = start_column;
            i++;
            current_column++;

            bool has_dot = false;
            bool error_occurred = false;

            while (true)
            {
                char_code = fgetc(file);
                current_column++;
                if (isdigit(char_code))
                {
                    if (i < MAX_TOKEN_VALUE_LEN - 1)
                    {
                        tokens[token_count].value[i] = char_code;
                        i++;
                    }
                }
                else if (char_code == '.' && !has_dot)
                {
                    int next = fgetc(file);
                    if (next != EOF)
                    {
                        current_column++;
                    }
                    if (isdigit(next))
                    {
                        has_dot = true;
                        if (i < MAX_TOKEN_VALUE_LEN - 2)
                        {
                            tokens[token_count].value[i] = '.';
                            i++;
                            tokens[token_count].value[i] = next;
                            i++;
                        }
                    }
                    else
                    {
                        if (next != EOF)
                        {
                            ungetc(next, file);
                            current_column--;
                        }
                        if (char_code != EOF)
                        {
                            ungetc(char_code, file);
                            current_column--;
                        }
                        break;
                    }
                }
                else if (char_code == '.' && has_dot)
                {
                    tokens[token_count].type = TOKEN_ERROR;
                    snprintf(tokens[token_count].value, MAX_TOKEN_VALUE_LEN, "[line: %d, column: %d] invalid second dot in a numeric literal", current_line, current_column);
                    error_occurred = true;

                    while ((char_code = fgetc(file)) != EOF && (isdigit(char_code) || char_code == '.'))
                    {
                        current_column++;
                    }
                    if (char_code != EOF)
                    {
                        ungetc(char_code, file);
                        current_column--;
                    }
                    break;
                }
                else
                {
                    if (char_code != EOF)
                    {
                        ungetc(char_code, file);
                        current_column--;
                    }
                    break;
                }
            }
            if (!error_occurred)
            {
                tokens[token_count].value[i] = '\0';
            }
            token_count++;
            continue;
        }
        // double operator ** == != <= >= -> and once operator
        if (char_code == '*' || char_code == '=' || char_code == '!' || char_code == '<' || char_code == '>' || char_code == '-' || char_code == '+' || char_code == '/' || char_code == '&' || char_code == '|')
        {
            int next_char = fgetc(file);
            bool is_double = false;
            if (next_char != EOF)
            {
                current_column++;
            }

            if ((char_code == '*' && next_char == '*') || (char_code == '=' && next_char == '=') || (char_code == '!' && next_char == '=') || (char_code == '>' && next_char == '=') || (char_code == '<' && next_char == '=') || (char_code == '&' && next_char == '&') || (char_code == '|' && next_char == '|') || (char_code == '+' && next_char == '+') || (char_code == '-' && next_char == '-'))
            {
                tokens[token_count].type = TOKEN_OPERATOR;
                tokens[token_count].value[0] = char_code;
                tokens[token_count].value[1] = next_char;
                tokens[token_count].value[2] = '\0';
                tokens[token_count].line = start_line;
                tokens[token_count].column = start_column;

                is_double = true;
            }
            else if (char_code == '-' && next_char == '>')
            {
                tokens[token_count].type = TOKEN_SYMBOLS;
                tokens[token_count].value[0] = char_code;
                tokens[token_count].value[1] = next_char;
                tokens[token_count].value[2] = '\0';
                tokens[token_count].line = start_line;
                tokens[token_count].column = start_column;

                is_double = true;
            }

            if (!is_double)
            {
                if (next_char != EOF)
                {
                    ungetc(next_char, file);
                    current_column--;
                }

                tokens[token_count].type = TOKEN_OPERATOR;
                tokens[token_count].value[0] = char_code;
                tokens[token_count].value[1] = '\0';
                tokens[token_count].line = start_line;
                tokens[token_count].column = start_column;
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
            tokens[token_count].line = start_line;
            tokens[token_count].column = start_column;

            token_count++;
            continue;
        }
        // ; ,
        if (char_code == ';' || char_code == ',' || char_code == '.')
        {
            tokens[token_count].type = TOKEN_SYMBOLS;
            tokens[token_count].value[0] = char_code;
            tokens[token_count].value[1] = '\0';
            tokens[token_count].line = start_line;
            tokens[token_count].column = start_column;

            token_count++;
            continue;
        }

        tokens[token_count].type = TOKEN_UNDEFINED;
        tokens[token_count].value[0] = char_code;
        tokens[token_count].value[1] = '\0';
        tokens[token_count].line = start_line;
        tokens[token_count].column = start_column;

        token_count++;
        continue;
    }
    tokens[token_count].type = TOKEN_EOF;
    snprintf(tokens[token_count].value, MAX_TOKEN_VALUE_LEN, "EOF");
    return token_count;
}