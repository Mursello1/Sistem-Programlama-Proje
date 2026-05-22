#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "utils.h"

#define MAX_FILES 32
#define MAX_SIZE  (200 * 1024 * 1024)

static void write_padded_10(FILE *out, long size)
{
    char buf[11];
    snprintf(buf, 11, "%010ld", size);
    fwrite(buf, 1, 10, out);
}

int create_archive(int argc, char *argv[])
{
    char *files[MAX_FILES];
    int file_count = 0;

    char *output_name = "a.sau";

    long total_size = 0;

    /* 1. parse args */
    for (int i = 2; i < argc; i++)
    {
        if (strcmp(argv[i], "-o") == 0)
        {
            if (i + 1 < argc)
                output_name = argv[i + 1];
            break;
        }

        files[file_count++] = argv[i];

        if (file_count > MAX_FILES)
        {
            printf("Max 32 files exceeded!\n");
            return 1;
        }
    }

    FILE *out = fopen(output_name, "wb");
    if (!out)
    {
        printf("Cannot create archive\n");
        return 1;
    }

    /* temp buffer for header */
    char header[8192] = {0};
    char temp[512];

    /* 2. build header info */
    for (int i = 0; i < file_count; i++)
    {
        if (!is_text_file(files[i]))
        {
            printf("%s giriş dosyasının formatı uyumsuzdur!\n", files[i]);
            fclose(out);
            return 1;
        }

        long size = get_file_size(files[i]);
        int perm = get_file_perm(files[i]);

        total_size += size;

        if (total_size > MAX_SIZE)
        {
            printf("200MB limit exceeded\n");
            fclose(out);
            return 1;
        }

        snprintf(temp, sizeof(temp), "|%s,%d,%ld|", files[i], perm, size);
        strcat(header, temp);
    }

    /* 3. write header size placeholder (10 bytes) */
    long header_size = strlen(header);

    write_padded_10(out, header_size);

    /* 4. write header */
    fwrite(header, 1, header_size, out);

    /* 5. write file contents */
    for (int i = 0; i < file_count; i++)
    {
        FILE *f = fopen(files[i], "rb");
        if (!f)
        {
            printf("File open error: %s\n", files[i]);
            fclose(out);
            return 1;
        }

        long size = get_file_size(files[i]);
        char *buffer = malloc(size);

        fread(buffer, 1, size, f);
        fwrite(buffer, 1, size, out);

        free(buffer);
        fclose(f);
    }

    fclose(out);

    printf("Archive created: %s\n", output_name);
    return 0;
}