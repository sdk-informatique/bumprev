#include "bumprev.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(int argc, char **argv)
{
    char *appname;
    char *rev_file;
    char *h_file;
    char *i_file;
    char *app_name;
    char *existing_revision;
    char *revision;
    char date[11];
    time_t now;
    struct tm *local;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <version> <appname>\n", argv[0]);
        return 1;
    }

    appname = duplicate_string(argv[2]);
    if (appname == NULL) {
        fprintf(stderr, "bumprev: memory allocation failed\n");
        return 1;
    }
    if (!ends_with(appname, "_rev")) {
        size_t length = strlen(appname);
        char *with_suffix = (char *)malloc(length + 5);

        if (with_suffix == NULL) {
            free(appname);
            fprintf(stderr, "bumprev: memory allocation failed\n");
            return 1;
        }
        memcpy(with_suffix, appname, length);
        memcpy(with_suffix + length, "_rev", 5);
        free(appname);
        appname = with_suffix;
    }

    rev_file = build_path(appname, ".rev");
    h_file = build_path(appname, ".h");
    i_file = build_path(appname, ".i");
    if (rev_file == NULL || h_file == NULL || i_file == NULL) {
        free(rev_file);
        free(h_file);
        free(i_file);
        free(appname);
        fprintf(stderr, "bumprev: memory allocation failed\n");
        return 1;
    }

    app_name = replace_all(appname, "_rev", "");
    if (app_name == NULL) {
        free(rev_file);
        free(h_file);
        free(i_file);
        free(appname);
        fprintf(stderr, "bumprev: memory allocation failed\n");
        return 1;
    }

    existing_revision = read_revision(rev_file);
    if (existing_revision == (char *)-1) {
        fprintf(stderr, "bumprev: cannot read file \"%s\"\n", rev_file);
        free(app_name);
        free(rev_file);
        free(h_file);
        free(i_file);
        free(appname);
        return 1;
    }

    if (existing_revision != NULL) {
        revision = increment_decimal(existing_revision);
        free(existing_revision);
        if (revision == NULL) {
            fprintf(stderr, "bumprev: invalid integer in file \"%s\"\n", rev_file);
            free(app_name);
            free(rev_file);
            free(h_file);
            free(i_file);
            free(appname);
            return 1;
        }
    } else {
        revision = duplicate_string("1");
        if (revision == NULL) {
            fprintf(stderr, "bumprev: memory allocation failed\n");
            free(app_name);
            free(rev_file);
            free(h_file);
            free(i_file);
            free(appname);
            return 1;
        }
        printf("bumprev: creating new file \"%s\"\n", rev_file);
    }

    if (!write_text_file(rev_file, revision)) {
        fprintf(stderr, "bumprev: cannot write file \"%s\"\n", rev_file);
        free(revision);
        free(app_name);
        free(rev_file);
        free(h_file);
        free(i_file);
        free(appname);
        return 1;
    }

    now = time(NULL);
    local = localtime(&now);
    if (local == NULL || strftime(date, sizeof(date), "%d.%m.%Y", local) == 0) {
        fprintf(stderr, "bumprev: cannot determine current date\n");
        free(revision);
        free(app_name);
        free(rev_file);
        free(h_file);
        free(i_file);
        free(appname);
        return 1;
    }

    if (!write_c_header(h_file, app_name, argv[1], revision, date)) {
        fprintf(stderr, "bumprev: cannot write file \"%s\"\n", h_file);
        free(revision);
        free(app_name);
        free(rev_file);
        free(h_file);
        free(i_file);
        free(appname);
        return 1;
    }

    if (!write_asm_include(i_file, app_name, argv[1], revision, date)) {
        fprintf(stderr, "bumprev: cannot write file \"%s\"\n", i_file);
        free(revision);
        free(app_name);
        free(rev_file);
        free(h_file);
        free(i_file);
        free(appname);
        return 1;
    }

    printf("bumprev: bumped %s to revision %s\n", appname, revision);

    free(revision);
    free(app_name);
    free(rev_file);
    free(h_file);
    free(i_file);
    free(appname);
    return 0;
}
