#include "bumprev.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

char *read_revision(const char *rev_file)
{
    FILE *file = fopen(rev_file, "r");
    char *line = NULL;
    size_t length = 0;
    size_t capacity = 0;
    int character;

    if (file == NULL) {
        if (errno == ENOENT) {
            return NULL;
        }
        return (char *)-1;
    }

    while ((character = fgetc(file)) != EOF) {
        if (character == '\n' || character == '\r') {
            break;
        }
        if (length + 1 >= capacity) {
            size_t new_capacity = capacity == 0 ? 128 : capacity * 2;
            char *new_line;

            if (capacity > SIZE_MAX / 2 ||
                new_capacity < capacity) {
                free(line);
                fclose(file);
                return (char *)-1;
            }
            new_line = (char *)realloc(line, new_capacity);
            if (new_line == NULL) {
                free(line);
                fclose(file);
                return (char *)-1;
            }
            line = new_line;
            capacity = new_capacity;
        }
        line[length++] = (char)character;
    }
    if (ferror(file)) {
        free(line);
        fclose(file);
        return (char *)-1;
    }
    fclose(file);

    if (line == NULL) {
        line = (char *)malloc(1);
        if (line == NULL) {
            return (char *)-1;
        }
    } else if (length + 1 > capacity) {
        free(line);
        return (char *)-1;
    }
    line[length] = '\0';
    return line;
}
