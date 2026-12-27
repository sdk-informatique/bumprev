#ifndef BUMPREV_H
#define BUMPREV_H

#include <stddef.h>
#include <stdint.h>

#ifndef SIZE_MAX
#define SIZE_MAX ((size_t)-1)
#endif

char *duplicate_string(const char *text);
int ends_with(const char *text, const char *suffix);
char *replace_all(const char *text, const char *old_text,
                  const char *new_text);
char *build_path(const char *base, const char *extension);
char *trim_whitespace(char *text);
char *normalize_magnitude(const char *digits);
int parse_decimal(const char *text, int *negative, char **magnitude);
char *increment_decimal(const char *text);
char *read_revision(const char *rev_file);
int write_text_file(const char *path, const char *text);
int write_c_header(const char *path, const char *app_name,
                   const char *version, const char *revision,
                   const char *date);
int write_asm_include(const char *path, const char *app_name,
                      const char *version, const char *revision,
                      const char *date);

#endif
