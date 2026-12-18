#include "../compiler.h"
#include "../helpers/expression_parser.h"

static const char *type_convert(const char *retron_type)
{
    if(strcmp(retron_type, "string") == 0)
    {
        return "char*";
    }
    else if(strcmp(retron_type, "long") == 0)
    {
        return "long long";
    }
    else 
    {
        return retron_type;
    }
}

void transpile(Token tokens[], int token_count, char output_string[MAX_OUTPUT_STRING])
{
    Token current_token;

    char *headers = "#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n#include <ctype.h>\n#include <math.h>\n#include <stdbool.h>\n";
    snprintf(output_string, MAX_OUTPUT_STRING, headers);


    // stdfunctions
    char* string_stdfunction_sum_string = "const char* sum_strings(char* str1, char* str2)\n{\n\tchar* return_str = (char*)malloc(strlen(str1) + strlen(str2) + 1);\n\tsnprintf(return_str, strlen(str1) + strlen(str2) + 1, \"%%s%%s\", str1, str2);\n\treturn return_str;\n}\n";
    snprintf(output_string, MAX_OUTPUT_STRING, "%s%s", output_string, string_stdfunction_sum_string);

    // classes
    for (int i = 0; i < token_count; i++)
    {
        current_token = tokens[i];
        if (current_token.type == TOKEN_KEYWORD && strcmp(current_token.value, "class") == 0)
        {
            current_token = tokens[++i];
            Token name_class_token = current_token;
            snprintf(output_string, MAX_OUTPUT_STRING, "%stypedef struct %s {\n", output_string, name_class_token.value);
            // field
            // method
            snprintf(output_string, MAX_OUTPUT_STRING, "%s} %s;\n", output_string, name_class_token.value);
            // realisation method
        }
    }
    // function
    // main
    snprintf(output_string, MAX_OUTPUT_STRING, "%sint main(int argc, char const *argv[])\n{\n", output_string);
    // code
    // }
    snprintf(output_string, MAX_OUTPUT_STRING, "%s\treturn 0;\n}\n", output_string);
}