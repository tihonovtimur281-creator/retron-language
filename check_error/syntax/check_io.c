#include "../../compiler.h"

int check_io(char errors[MAX_ERRORS][MAX_ERRORS_VALUE_LEN], int error_count, Token tokens[], int token_count)
{
    for (int i = 0; i < token_count; i++)
    {
        if (error_count >= MAX_ERRORS)
        {
            break;
        }

        Token current_token = tokens[i];
        if (current_token.type == TOKEN_KEYWORD)
        {
            if (strcmp(current_token.value, "echo") == 0)
            {
                i++;
                bool expect_param = true;
                bool found_semicolon = false;

                while (i < token_count && tokens[i].type != TOKEN_EOF)
                {
                    current_token = tokens[i];

                    if (current_token.type == TOKEN_SYMBOLS && strcmp(current_token.value, ";") == 0)
                    {
                        found_semicolon = true;
                        break;
                    }

                    if (expect_param)
                    {
                        if (current_token.type == TOKEN_IDENTIFIER && i + 1 < token_count &&
                            tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "(") == 0)
                        {
                            int end_bracket = where_round_bracket_end(tokens, token_count, i + 1);
                            if (end_bracket == -1)
                            {
                                snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: unclosed '(' in echo [line: %d, column: %d]", tokens[i + 1].line, tokens[i + 1].column);
                                break;
                            }
                            i = end_bracket + 1;
                            expect_param = false;
                        }
                        else if (current_token.type == TOKEN_IDENTIFIER && i + 2 < token_count && tokens[i + 1].type == TOKEN_SYMBOLS && strcmp(tokens[i + 1].value, ".") == 0 && tokens[i + 2].type == TOKEN_IDENTIFIER)
                        {
                            i += 3;
                            expect_param = false;
                        }
                        else if (current_token.type == TOKEN_IDENTIFIER && tokens[i + 1].type == TOKEN_BRACKET && strcmp(tokens[i + 1].value, "[") == 0)
                        {
                            i += 4;
                            current_token = tokens[i];

                            while (current_token.type == TOKEN_BRACKET && strcmp(current_token.value, "[")==0)
                            {
                                i += 3;
                                current_token = tokens[i];
                            }
                            
                            expect_param = false;
                        }
                        else if (current_token.type == TOKEN_IDENTIFIER || current_token.type == TOKEN_BOOL || current_token.type == TOKEN_CHAR || current_token.type == TOKEN_NUMBER || current_token.type == TOKEN_STRING)
                        {
                            i++;
                            expect_param = false;
                        }
                        else if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "this") == 0 && tokens[i + 1].type == TOKEN_SYMBOLS && strcmp(tokens[i + 1].value, ".") == 0 && tokens[i + 2].type == TOKEN_IDENTIFIER)
                        {
                            i += 3;
                            expect_param = false;
                        }
                        else
                        {
                            snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: parameter expected [line: %d, column: %d]", current_token.line, current_token.column);
                            break;
                        }
                    }
                    else
                    {
                        if (current_token.type == TOKEN_SYMBOLS && strcmp(current_token.value, ",") == 0)
                        {
                            expect_param = true;
                            i++;
                        }
                        else
                        {
                            snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: expected ',' between echo parameters [line: %d, column: %d]", current_token.line, current_token.column);
                            break;
                        }
                    }
                }

                if (found_semicolon && expect_param)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: trailing comma or missing parameter before ';' [line: %d, column: %d]", current_token.line, current_token.column);
                }
            }
            else if (strcmp(current_token.value, "input") == 0)
            {
                if (i + 1 >= token_count || tokens[i + 1].type != TOKEN_IDENTIFIER)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: variable identifier expected after 'input' [line: %d, column: %d]", current_token.line, current_token.column);
                    continue;
                }

                i++;
                if (i + 2 < token_count && tokens[i + 1].type == TOKEN_SYMBOLS && strcmp(tokens[i + 1].value, ".") == 0 && tokens[i + 2].type == TOKEN_IDENTIFIER)
                {
                    i += 2;
                }

                if (i + 1 >= token_count || tokens[i + 1].type != TOKEN_SYMBOLS || strcmp(tokens[i + 1].value, ";") != 0)
                {
                    snprintf(errors[error_count++], MAX_ERRORS_VALUE_LEN, "SyntaxError: expected ';' after input variable [line: %d, column: %d]", tokens[i].line, tokens[i].column);
                }
            }
        }
    }

    return error_count;
}
