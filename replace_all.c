#include "bumprev.h"

#include <stdlib.h>
#include <string.h>

char *replace_all(const char *text, const char *old_text,
                  const char *new_text)
{
    size_t old_length = strlen(old_text);
    size_t new_length = strlen(new_text);
    size_t text_length = strlen(text);
    size_t capacity = text_length + 1;
    size_t count = 0;
    size_t i;
    char *result;
    char *destination;

    if (old_length == 0) {
        return duplicate_string(text);
    }

    for (i = 0; i + old_length <= text_length; ++i) {
        if (memcmp(text + i, old_text, old_length) == 0) {
            ++count;
            i += old_length - 1;
        }
    }

    if (count != 0) {
        if (new_length > old_length) {
            if (count > (SIZE_MAX - capacity) / (new_length - old_length)) {
                return NULL;
            }
            capacity += count * (new_length - old_length);
        } else if (old_length > new_length) {
            capacity -= count * (old_length - new_length);
        }
    }

    result = (char *)malloc(capacity);
    if (result == NULL) {
        return NULL;
    }

    destination = result;
    i = 0;
    while (i < text_length) {
        if (i + old_length <= text_length &&
            memcmp(text + i, old_text, old_length) == 0) {
            memcpy(destination, new_text, new_length);
            destination += new_length;
            i += old_length;
        } else {
            *destination++ = text[i++];
        }
    }
    *destination = '\0';
    return result;
}
