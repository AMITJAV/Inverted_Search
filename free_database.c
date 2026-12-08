#include "main.h"

void free_database(MainNode *hash_table[])
{
    for (int i = 0; i < SIZE; i++)
    {
        MainNode *main = hash_table[i];

        while (main != NULL)
        {
            MainNode *temp_main = main;
            main = main->link;

            SubNode *sub = temp_main->sub_link;

            while (sub != NULL)
            {
                SubNode *temp_sub = sub;
                sub = sub->link;

                free(temp_sub);
            }

            free(temp_main);
        }

        hash_table[i] = NULL;
    }

    printf("Database memory released successfully!\n");
}