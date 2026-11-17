#include "../../compiler.h"

int check_loop(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        Token current_token = tokens[i];
        if (current_token.type == TOKEN_KEYWORD)
        {
            if (strcmp(current_token.value, "for") == 0)
            {
                int end_bracket_index = where_round_bracket_end(tokens, token_count, i + 1);
                if (end_bracket_index == -1)
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect loop declaration [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                    continue;
                }
                i += 2;
                current_token = tokens[i];

                int semicolon_count = 0;

                int j = i;
                while (j < end_bracket_index)
                {
                    if (tokens[j].type == TOKEN_SYMBOLS && strcmp(tokens[j].value, ";") == 0)
                    {
                        semicolon_count++;
                    }
                    j++;
                }

                if (semicolon_count == 2)
                {
                    if (((current_token.type == TOKEN_TYPE && tokens[i + 1].type == TOKEN_IDENTIFIER) || (current_token.type == TOKEN_IDENTIFIER && tokens[i + 1].type == TOKEN_IDENTIFIER)) && (tokens[i + 2].type == TOKEN_OPERATOR && strcmp(tokens[i + 2].value, "=") == 0) && (tokens[i + 3].type == TOKEN_BOOL || tokens[i + 3].type == TOKEN_CHAR || tokens[i + 3].type == TOKEN_NUMBER || tokens[i + 3].type == TOKEN_STRING || (tokens[i + 3].type == TOKEN_IDENTIFIER && strcmp(tokens[i + 4].value, "(") == 0 && strcmp(tokens[i + 5].value, ")") == 0)))
                    {
                        if (tokens[i + 3].type == TOKEN_IDENTIFIER)
                        {
                            i += 6;
                        }
                        else
                        {
                            i += 4;
                        }
                    }
                    else if (current_token.type == TOKEN_IDENTIFIER && (tokens[i + 1].type == TOKEN_OPERATOR && strcmp(tokens[i + 1].value, "=") == 0) && (tokens[i + 2].type == TOKEN_BOOL || tokens[i + 2].type == TOKEN_CHAR || tokens[i + 2].type == TOKEN_NUMBER || tokens[i + 2].type == TOKEN_STRING || (tokens[i + 2].type == TOKEN_IDENTIFIER && strcmp(tokens[i + 3].value, "(") == 0 && strcmp(tokens[i + 4].value, ")") == 0)))
                    {
                        if (tokens[i + 2].type == TOKEN_IDENTIFIER)
                        {
                            i += 5;
                        }
                        else
                        {
                            i += 3;
                        }
                    }
                    else
                    {
                        snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: The first part of the series must necessarily include a definition [line: %d, column: %d]", current_token.line, current_token.column);
                        error_count++;
                        i = end_bracket_index;
                        continue;
                    }

                    current_token = tokens[i];

                    bool has_condition_error = false;

                    while (i < end_bracket_index && !(current_token.type == TOKEN_SYMBOLS && strcmp(current_token.value, ";") == 0))
                    {
                        if (current_token.type == TOKEN_TYPE || current_token.type == TOKEN_KEYWORD || current_token.type == TOKEN_SYMBOLS || (current_token.type == TOKEN_IDENTIFIER && tokens[i + 1].type == TOKEN_IDENTIFIER))
                        {
                            snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect condition in a 'for' loop [line: %d, column: %d]", current_token.line, current_token.column);
                            error_count++;
                            has_condition_error = true;
                            break;
                        }
                        i++;
                        current_token = tokens[i];
                    }

                    if (has_condition_error)
                    {
                        i = end_bracket_index;
                        continue;
                    }

                    i++;
                    current_token = tokens[i];

                    while (i < end_bracket_index)
                    {
                        if (current_token.type == TOKEN_IDENTIFIER && tokens[i + 1].type == TOKEN_IDENTIFIER)
                        {
                            snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect final action in a 'for' loop [line: %d, column: %d]", current_token.line, current_token.column);
                            error_count++;
                            break;
                        }
                        else if (current_token.type == TOKEN_KEYWORD)
                        {
                            if (strcmp(current_token.value, "echo") != 0 && strcmp(current_token.value, "input") != 0)
                            {
                                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: using a keyword other than 'echo' or 'input' in a 'for' loop declaration [line: %d, column: %d]", current_token.line, current_token.column);
                                error_count++;
                                break;
                            }
                        }
                        i++;
                        current_token = tokens[i];
                    }

                    current_token = tokens[end_bracket_index + 1];

                    if (!(current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "{") == 0))
                    {
                        snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: absence of a loop body [line: %d, column: %d]", current_token.line, current_token.column);
                        error_count++;
                        i = end_bracket_index;
                        continue;
                    }
                }
                else
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: There should be only two ';' in a for loop [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                    i = end_bracket_index;
                    continue;
                }
            }
            else if (strcmp(current_token.value, "while") == 0)
            {
                i++;
                current_token = tokens[i];

                int end_bracket_index = where_round_bracket_end(tokens, token_count, i);

                if (end_bracket_index == -1)
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect loop declaration [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                    continue;
                }

                i++;
                current_token = tokens[i];

                if (strcmp(current_token.value, ")") == 0)
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: absence of a condition in a 'while' loop [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                    continue;
                }

                while (i < end_bracket_index)
                {
                    if (current_token.type == TOKEN_SYMBOLS)
                    {
                        if (strcmp(current_token.value, ".") == 0)
                        {
                            Token old_token = tokens[i - 1];
                            Token next_token = tokens[i + 1];
                            if (next_token.type == TOKEN_IDENTIFIER && old_token.type == TOKEN_IDENTIFIER)
                            {
                                ;
                            }
                            else
                            {
                                snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect condition in a 'while' loop [line: %d, column: %d]", current_token.line, current_token.column);
                                error_count++;
                                break;
                            }
                        }
                        else
                        {
                            snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect condition in a 'while' loop [line: %d, column: %d]", current_token.line, current_token.column);
                            error_count++;
                            break;
                        }
                    }
                    else if (current_token.type == TOKEN_TYPE)
                    {
                        snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect condition in a 'while' loop [line: %d, column: %d]", current_token.line, current_token.column);
                        error_count++;
                        break;
                    }
                    else if (current_token.type == TOKEN_KEYWORD)
                    {
                        snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect condition in a 'while' loop [line: %d, column: %d]", current_token.line, current_token.column);
                        error_count++;
                        break;
                    }
                    else if (current_token.type == TOKEN_IDENTIFIER && tokens[i + 1].type == TOKEN_IDENTIFIER)
                    {
                        snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: incorrect condition in a 'while' loop [line: %d, column: %d]", current_token.line, current_token.column);
                        error_count++;
                        break;
                    }

                    i++;
                    current_token = tokens[i];
                }

                i++;
                current_token = tokens[i];

                if (current_token.type != TOKEN_BRACKET || strcmp(current_token.value, "{") != 0)
                {
                    snprintf(errors[error_count], MAX_ERRORS_VALUE_LEN, "SyntaxError: absence of a 'while' loop body [line: %d, column: %d]", current_token.line, current_token.column);
                    error_count++;
                    continue;
                }
            }
        }
    }
    return error_count;
}