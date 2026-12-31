@echo off

cd /d "%~dp0.."

if not exist output mkdir output

cd ./output

if not exist debug mkdir debug

cd ..

set GCC_FLAGS =-g3 -O0 -DDEBUG -finput-charset=UTF-8 -fexec-charset=UTF-8 -Wstringop-overflow=1

echo [1/5] Build retron_core.dll {Debug}...
gcc -shared -DRETRON_CORE_EXPORTS %GCC_FLAGS% lexer.c symbol_table.c helpers\print_tokens.c helpers\where_bracket_end.c helpers\expression_parser.c -o output\debug\retron_core.dll
if %errorlevel% neq 0 exit /b %errorlevel%

echo [2/5] Build retron_syntax.dll {Debug}...
gcc -shared -DRETRON_SYNTAX_EXPORTS %GCC_FLAGS% check_error\lexical\check_error_token.c check_error\lexical\check_undefined.c check_error\syntax\check_bracket_imbalance.c check_error\syntax\check_class_declaration.c check_error\syntax\check_condition.c check_error\syntax\check_excessive_semicolon.c check_error\syntax\check_expression.c check_error\syntax\check_function_declaration.c check_error\syntax\check_io.c check_error\syntax\check_loop.c check_error\syntax\check_presence_semicolon.c output\debug\retron_core.dll -o output\debug\retron_syntax.dll
if %errorlevel% neq 0 exit /b %errorlevel%

echo [3/5] Build retron_semantic.dll {Debug}...
gcc -shared -DRETRON_SEMANTIC_EXPORTS %GCC_FLAGS% check_error\semantic\check_break_and_continue_outside_loop.c check_error\semantic\check_character_literal_overflow.c check_error\semantic\check_code_after_return.c check_error\semantic\check_function_call_arguments.c check_error\semantic\check_return_type.c check_error\semantic\check_type_in_input.c check_error\semantic\check_type_mismatch_during_assignment.c check_error\semantic\check_undeclared_field.c check_error\semantic\check_undeclared_functions.c check_error\semantic\check_undeclared_variables.c check_error\semantic\filling_symbol_table.c output\debug\retron_core.dll -o output\debug\retron_semantic.dll
if %errorlevel% neq 0 exit /b %errorlevel%

echo [4/5] Build retron_transpile.dll {Debug}...
gcc -shared -DRETRON_TRANSPILE_EXPORTS %GCC_FLAGS% transpile\transpile.c transpile\expr_parser.c transpile\transpile_array_init.c output\debug\retron_core.dll -o output\debug\retron_transpile.dll
if %errorlevel% neq 0 exit /b %errorlevel%

echo [5/5] Build retron.exe {Debug}...
gcc %GCC_FLAGS% -Wl,--stack,268435456 main.c output\debug\retron_core.dll output\debug\retron_syntax.dll output\debug\retron_semantic.dll output\debug\retron_transpile.dll -o output\debug\retron.exe
if %errorlevel% neq 0 exit /b %errorlevel%
