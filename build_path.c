#include "bumprev.h"

#include <stdlib.h>
#include <string.h>

char *build_path(const char *base, const char *extension)
{
    size_t base_length = strlen(base);
    size_t extension_length = strlen(extension);
    char *path = (char *)malloc(base_length + extension_length + 1);

    if (path != NULL) {
        memcpy(path, base, base_length);
        memcpy(path + base_length, extension, extension_length + 1);
    }
    return path;
}
