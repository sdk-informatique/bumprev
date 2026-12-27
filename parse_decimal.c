#include "bumprev.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int parse_decimal(const char *text, int *negative, char **magnitude)
{
    char *normalized;
    char *digits;
    char *cursor;
    const char *read;
    size_t length;
    size_t digit_count = 0;

    text = trim_whitespace((char *)text);
    *negative = 0;

    if (*text == '+' || *text == '-') {
        if (*text == '-') {
            *negative = 1;
        }
        ++text;
    }
    if (*text == '\0') {
        return 0;
    }

    length = strlen(text);
    digits = (char *)malloc(length + 1);
    if (digits == NULL) {
        return -1;
    }

    cursor = digits;
    read = text;
    while (*read != '\0') {
        if (isdigit((unsigned char)*read)) {
            *cursor++ = *read++;
            ++digit_count;
        } else if (*read == '_' && digit_count != 0 &&
                   isdigit((unsigned char)read[1])) {
            ++read;
        } else {
            free(digits);
            return 0;
        }
    }
    *cursor = '\0';

    if (digit_count == 0) {
        free(digits);
        return 0;
    }

    normalized = normalize_magnitude(digits);
    free(digits);
    if (normalized == NULL) {
        return -1;
    }
    if (strcmp(normalized, "0") == 0) {
        *negative = 0;
    }
    *magnitude = normalized;
    return 1;
}
