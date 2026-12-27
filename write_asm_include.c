#include "bumprev.h"

#include <stdio.h>

int write_asm_include(const char *path, const char *app_name,
                      const char *version, const char *revision,
                      const char *date)
{
    FILE *file = fopen(path, "w");

    if (file == NULL) {
        return 0;
    }

    fprintf(file, "VERSION\t\tEQU\t%s\n", version);
    fprintf(file, "REVISION\tEQU\t%s\n\n", revision);
    fprintf(file, "DATE\tMACRO\n");
    fprintf(file, "\t\tdc.b '%s'\n", date);
    fprintf(file, "\t\tENDM\n\n");
    fprintf(file, "VERS\tMACRO\n");
    fprintf(file, "\t\tdc.b '%s %s.%s'\n", app_name, version, revision);
    fprintf(file, "\t\tENDM\n\n");
    fprintf(file, "VSTRING\tMACRO\n");
    fprintf(file, "\t\tdc.b '%s %s.%s (%s)',13,10,0\n",
            app_name, version, revision, date);
    fprintf(file, "\t\tENDM\n\n");
    fprintf(file, "VERSTAG\tMACRO\n");
    fprintf(file, "\t\tdc.b 0,'$VER: %s %s.%s (%s)',0\n",
            app_name, version, revision, date);
    fprintf(file, "\t\tENDM\n");

    return fclose(file) == 0;
}
