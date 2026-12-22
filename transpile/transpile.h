#ifndef TRANSPILE_H
#define TRANSPILE_H

#include "../compiler.h"

#ifdef _WIN32
    #ifdef RETRON_TRANSPILE_EXPORTS
        #define TRANSPILE_API __declspec(dllexport)
    #else
        #define TRANSPILE_API __declspec(dllimport)
    #endif
#else
    #define TRANSPILE_API
#endif

TRANSPILE_API void transpile(Token tokens[], int token_count, char output_string[MAX_OUTPUT_STRING]);

#endif // TRANSPILE_H
