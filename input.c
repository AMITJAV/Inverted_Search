#include "main.h"

int read_and_validate_files(int argc, char *argv[],FileInfo files[])
{
    int count = 0;

    for (int i = 1; i < argc; i++)
    {
        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL)
        {
            printf("ERROR: File %s does not exist\n", argv[i]);
            continue;
        }

        fclose(fp);

        // Check duplicate filenames
        int duplicate = 0;

        for (int j = 0; j < count; j++)
        {
            if (strcmp(files[j].file_name, argv[i]) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
        {
            printf("INFO: Duplicate file %s ignored\n", argv[i]);
            continue;
        }

        if (strlen(argv[i]) >= sizeof(files[count].file_name))
        {
            printf("ERROR: Filename too long: %s\n", argv[i]);
            continue;
        }

        strcpy(files[count].file_name, argv[i]);
        count++;

        printf("INFO: File %s added successfully\n", argv[i]);

        if (count == MAX_FILES)
            break;
    }

    return count;
}