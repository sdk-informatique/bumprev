#include "bumprev.h"

#include <string.h>

int ends_with(const char *text, const char *suffix)
{
    size_t text_length = strlen(text);
    size_t suffix_length = strlen(suffix);

    if (suffix_length > text_length) {
        return 0;
    }
    return strcmp(text + text_length - suffix_length, suffix) == 0;
}
