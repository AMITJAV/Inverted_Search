
#include "main.h"

int create_database(FileInfo files[], int file_count,MainNode *hash_table[])
{
    FILE *fp;
    char word[50];

    for (int i = 0; i < file_count; i++)
    {
        fp = fopen(files[i].file_name, "r");

        if (fp == NULL)
        {
            printf("ERROR: Unable to open %s\n",files[i].file_name);
            continue;
        }

        printf("Reading file: %s\n", files[i].file_name);

        while (fscanf(fp, "%49s", word) == 1)
        {
            int j = 0;
            int k = 0;

            while (word[j] != '\0')
            {
                if (isalnum((unsigned char)word[j]))
                {
                    word[k] = tolower((unsigned char)word[j]);
                    k++;
                }

                j++;
            }

            word[k] = '\0';

            // Ignore empty tokens
            if (k == 0)
                continue;

            if (insert_word(word, files[i].file_name,hash_table) == FAILURE)
            {
                printf("ERROR: Insertion failed for %s\n", word);
                fclose(fp);
                return FAILURE;
            }
        }

        fclose(fp);
    }

    printf("\nDatabase created successfully!\n");

    return SUCCESS;
}
