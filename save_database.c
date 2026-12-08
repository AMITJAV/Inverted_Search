#include "main.h"

int save_database(MainNode *hash_table[])
{
    FILE *fp = fopen("backup.txt", "w");

    if (fp == NULL)
    {
        printf("ERROR: Unable to open backup.txt\n");
        return FAILURE;
    }

    int flag = 0;

    for (int i = 0; i < SIZE; i++)
    {
        MainNode *temp = hash_table[i];

        while (temp != NULL)
        {
            flag = 1;

            // Write hash index
            fprintf(fp, "#%d;", i);

            // Write word
            fprintf(fp, "%s;", temp->word);

            // Write file count
            fprintf(fp, "%d;", temp->file_count);

            // Traverse subnode list
            SubNode *sub = temp->sub_link;

            while (sub != NULL)
            {
                // Write filename
                fprintf(fp, "%s;", sub->file_name);

                // Write word count
                fprintf(fp, "%d;", sub->word_count);

                sub = sub->link;
            }

            // End of record
            fprintf(fp, "#\n");

            temp = temp->link;
        }
    }

    fclose(fp);

    if (flag == 0)
    {
        printf("INFO: Database is empty\n");
        return FAILURE;
    }

    printf("Database saved successfully in backup.txt\n");

    return SUCCESS;
}