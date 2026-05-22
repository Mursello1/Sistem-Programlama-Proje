#include "utils.h"
#include <stdio.h>
#include <sys/stat.h>

int is_text_file(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return 0;

    int c;
    while ((c = fgetc(f)) != EOF)
    {
        /* NULL byte = kesin binary */
        if (c == 0)
        {
            fclose(f);
            return 0;
        }

        /* kontrol karakterleri (tab, newline hariç) */
        if ((c < 9) || (c > 13 && c < 32))
        {
            fclose(f);
            return 0;
        }
    }

    fclose(f);
    return 1;
}

long get_file_size(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return -1;

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fclose(f);

    return size;
}

int get_file_perm(const char *path)
{
    struct stat st;
    if (stat(path, &st) == -1)
        return 0;

    return st.st_mode & 0777;
}