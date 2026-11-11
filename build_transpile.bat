@echo off

gcc main.c lexer.c ./check_error/lexical/check_undefined.c ./check_error/lexical/check_error_token.c check_error\syntax\check_bracket_imbalance.c check_error\syntax\check_presence_semicolon.c check_error\syntax\check_excessive_semicolon.c check_error\syntax\check_function_declaration.c check_error\syntax\check_class_declaration.c check_error\syntax\check_expression.c -o output/main.exe