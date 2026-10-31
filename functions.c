#include "./compiler.h"

bool is_custom_type(const char *word)
{
    for (size_t i = 0; i < custom_types_count; i++)
    {
        if (strcmp(custom_types[i], word) == 0)
        {
            return true;
        }
    }
    return false;
}