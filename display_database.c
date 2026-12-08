#include "main.h"

int display_database(MainNode *hash_table[])
{
    int flag = 0;

    //printf("\n------------------------------------------------------------------\n");
    //printf("\n");
    printf("\n==================================================================\n");
    printf("                            DATABASE\n");
    printf("==================================================================\n");
    printf("%-10s %-15s %-12s %-15s %-12s\n","INDEX", "WORD", "FILE COUNT","FILE NAME", "WORD COUNT");
    printf("------------------------------------------------------------------\n");

    for (int i = 0; i < SIZE; i++)
    {
        MainNode *temp = hash_table[i];

        while (temp != NULL)
        {
            flag = 1;

            SubNode *sub = temp->sub_link;

            while (sub != NULL)
            {
                printf("%-10d %-15s %-12d %-15s %-12d\n",i,temp->word,temp->file_count,sub->file_name,sub->word_count);
                sub = sub->link;
            }

            temp = temp->link;
        }
    }

    if (flag == 0)
    {
        printf("INFO: Database is empty\n");
        return FAILURE;
    }

    printf("------------------------------------------------------------------\n");

    return SUCCESS;
}