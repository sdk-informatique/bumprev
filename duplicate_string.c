#include "bumprev.h"

#include <stdlib.h>
#include <string.h>

char *duplicate_string(const char *text)
{
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);

    if (copy != NULL) {
        memcpy(copy, text, length + 1);
    }
    return copy;
}
