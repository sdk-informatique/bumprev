#include "bumprev.h"

#include <stdlib.h>
#include <string.h>

char *normalize_magnitude(const char *digits)
{
    size_t length = strlen(digits);
    size_t start = 0;
    char *magnitude;

    while (start < length && digits[start] == '0') {
        ++start;
    }
    if (start == length) {
        magnitude = (char *)malloc(2);
        if (magnitude != NULL) {
            magnitude[0] = '0';
            magnitude[1] = '\0';
        }
        return magnitude;
    }

    length -= start;
    magnitude = (char *)malloc(length + 1);
    if (magnitude != NULL) {
        memcpy(magnitude, digits + start, length + 1);
    }
    return magnitude;
}
