@echo off
cd /d "%~dp0.."

if not exist output mkdir output

gcc main.c lexer.c ./check_error/lexical/check_undefined.c ./check_error/lexical/check_error_token.c check_error\syntax\check_bracket_imbalance.c check_error\syntax\check_presence_semicolon.c check_error\syntax\check_excessive_semicolon.c check_error\syntax\check_function_declaration.c check_error\syntax\check_class_declaration.c check_error\syntax\check_expression.c check_error\syntax\check_loop.c helpers\where_bracket_end.c check_error\syntax\check_condition.c check_error\syntax\check_io.c symbol_table.c helpers\print_tokens.c check_error\semantic\filling_symbol_table.c check_error\semantic\check_undeclared_variables.c check_error\semantic\check_undeclared_functions.c check_error\semantic\check_undeclared_field.c check_error\semantic\check_type_mismatch_during_assignment.c helpers\expression_parser.c -o output/main.exe