#include "bumprev.h"

#include <stdlib.h>
#include <string.h>

char *increment_decimal(const char *text)
{
    int negative;
    char *magnitude;
    char *result;
    int status = parse_decimal(text, &negative, &magnitude);

    if (status != 1) {
        return NULL;
    }

    if (!negative) {
        size_t length = strlen(magnitude);
        int carry = 1;
        size_t i;

        result = (char *)malloc(length + 2);
        if (result == NULL) {
            free(magnitude);
            return NULL;
        }

        i = length;
        while (i > 0 && carry) {
            --i;
            if (magnitude[i] == '9') {
                magnitude[i] = '0';
            } else {
                ++magnitude[i];
                carry = 0;
            }
        }

        if (carry) {
            result[0] = '1';
            memcpy(result + 1, magnitude, length);
            result[length + 1] = '\0';
        } else {
            memcpy(result, magnitude, length + 1);
        }
    } else {
        size_t length = strlen(magnitude);
        char *absolute;
        size_t i;
        int borrow = 1;

        if (strcmp(magnitude, "0") == 0) {
            absolute = duplicate_string("1");
        } else {
            absolute = (char *)malloc(length + 1);
            if (absolute != NULL) {
                memcpy(absolute, magnitude, length + 1);
                i = length;
                while (i > 0 && borrow) {
                    --i;
                    if (absolute[i] == '0') {
                        absolute[i] = '9';
                    } else {
                        --absolute[i];
                        borrow = 0;
                    }
                }
                i = 0;
                while (absolute[i] == '0' && absolute[i + 1] != '\0') {
                    ++i;
                }
                if (i != 0) {
                    memmove(absolute, absolute + i, strlen(absolute + i) + 1);
                }
            }
        }

        if (absolute == NULL) {
            free(magnitude);
            return NULL;
        }
        if (strcmp(absolute, "0") == 0) {
            result = duplicate_string("0");
        } else {
            result = (char *)malloc(strlen(absolute) + 2);
            if (result != NULL) {
                result[0] = '-';
                memcpy(result + 1, absolute, strlen(absolute) + 1);
            }
        }
        free(absolute);
    }

    free(magnitude);
    return result;
}
