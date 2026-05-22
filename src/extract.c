#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "extract.h"

#define MAX_PATH 1024

static void make_dir_if_needed(const char *dir)
{
    if (!dir) return;
    mkdir(dir, 0755);
}

static void join_path(char *out, const char *dir, const char *file)
{
    if (!dir)
    {
        snprintf(out, MAX_PATH, "%s", file);
    }
    else
    {
        snprintf(out, MAX_PATH, "%s/%s", dir, file);
    }
}

int extract_archive(const char *archive_name, const char *out_dir)
{
    FILE *fp = fopen(archive_name, "rb");
    if (!fp)
    {
        printf("Arşiv dosyası uygunsuz veya bozuk!\n");
        return 1;
    }

    /* 1. read 10 byte header size */
    char size_str[11] = {0};
    fread(size_str, 1, 10, fp);

    int header_size = atoi(size_str);
    if (header_size <= 0)
    {
        printf("Arşiv dosyası uygunsuz veya bozuk!\n");
        fclose(fp);
        return 1;
    }

    /* 2. read header */
    char *header = malloc(header_size + 1);
    fread(header, 1, header_size, fp);
    header[header_size] = '\0';

    /* ensure output dir exists */
    make_dir_if_needed(out_dir);

    /* 3. parse header */
    char *p = header;

    while (*p)
    {
        if (*p != '|')
        {
            p++;
            continue;
        }

        p++; /* skip '|' */

        char filename[256];
        int perm;
        long size;

        /* parse: filename,perm,size| */
        int i = 0;

        while (*p && *p != ',')
            filename[i++] = *p++;
        filename[i] = '\0';

        if (*p == ',') p++;

        perm = atoi(p);

        while (*p && *p != ',')
            p++;

        if (*p == ',') p++;

        size = atol(p);

        while (*p && *p != '|')
            p++;

        if (*p == '|')
            p++;

        /* 4. create file path */
        char path[MAX_PATH];
        join_path(path, out_dir, filename);

        FILE *out = fopen(path, "wb");
        if (!out)
        {
            printf("Dosya oluşturulamadı: %s\n", path);
            free(header);
            fclose(fp);
            return 1;
        }

        /* 5. read file data */
        char *buffer = malloc(size);
        if (!buffer)
        {
            printf("Memory error\n");
            fclose(out);
            free(header);
            fclose(fp);
            return 1;
        }

        fread(buffer, 1, size, fp);
        fwrite(buffer, 1, size, out);

        free(buffer);
        fclose(out);

        /* 6. restore permission */
        chmod(path, perm);
    }

    free(header);
    fclose(fp);

    printf("Extraction completed: %s\n", archive_name);
    return 0;
}