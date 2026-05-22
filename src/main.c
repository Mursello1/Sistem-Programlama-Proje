#include <stdio.h>
#include <string.h>

#include "archive.h"
#include "extract.h"

static void usage()
{
    printf("Usage:\n");
    printf("  ./tarsau -b file1 file2 ... -o archive.sau\n");
    printf("  ./tarsau -a archive.sau [output_dir]\n");
}

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        usage();
        return 1;
    }

    if (strcmp(argv[1], "-b") == 0)
    {
        return create_archive(argc, argv);
    }

    if (strcmp(argv[1], "-a") == 0)
    {
        const char *archive = argv[2];
        const char *outdir = NULL;

        if (argc >= 4)
            outdir = argv[3];

        return extract_archive(archive, outdir);
    }

    usage();
    return 1;
}