#include "main.h"

int search_database(MainNode *hash_table[], char *word)
{
    int index;

    // Convert search word to lowercase
    for (int i = 0; word[i] != '\0'; i++)
    {
        word[i] = tolower((unsigned char)word[i]);
    }

    // Calculate hash index
    if (isalpha((unsigned char)word[0]))
        index = word[0] - 'a' + 1;
    else
        index = 0;

    // Search in the corresponding hash index
    MainNode *temp = hash_table[index];

    while (temp != NULL)
    {
        if (strcmp(temp->word, word) == 0)
        {
            printf("\nWord '%s' found!\n", word);
            printf("File count: %d\n", temp->file_count);

            SubNode *sub = temp->sub_link;

            while (sub != NULL)
            {
                printf("File: %s | Word count: %d\n",sub->file_name, sub->word_count);

                sub = sub->link;
            }

            return SUCCESS;
        }

        temp = temp->link;
    }

    printf("\nINFO: Word '%s' not found in database\n", word);

    return FAILURE;
}