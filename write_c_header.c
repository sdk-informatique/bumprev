#include "bumprev.h"

#include <stdio.h>

int write_c_header(const char *path, const char *app_name,
                   const char *version, const char *revision,
                   const char *date)
{
    FILE *file = fopen(path, "w");

    if (file == NULL) {
        return 0;
    }

    fprintf(file, "#define VERSION     %s\n", version);
    fprintf(file, "#define REVISION    %s\n", revision);
    fprintf(file, "#define DATE        \"%s\"\n", date);
    fprintf(file, "#define VERS        \"%s %s.%s\"\n",
            app_name, version, revision);
    fprintf(file, "#define VSTRING     \"%s %s.%s (%s)\\\\r\\\\n\"\n",
            app_name, version, revision, date);
    fprintf(file, "#define VERSTAG     \"\\\\0$VER: %s %s.%s (%s)\"\n",
            app_name, version, revision, date);

    return fclose(file) == 0;
}
