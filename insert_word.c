#include "main.h"

int insert_word(char *word, char *filename,MainNode *hash_table[])
{
    int index;

    // Calculate hash index
    if (isalpha(word[0]))
        index = tolower(word[0]) - 'a' + 1;
    else
        index = 0;

    // Search for word in main node list
    MainNode *temp = hash_table[index];

    while (temp != NULL)
    {
        if (strcmp(temp->word, word) == 0)
            break;

        temp = temp->link;
    }

    // If word does not exist, create main node
    if (temp == NULL)
    {
        MainNode *new_main = malloc(sizeof(MainNode));

        if (new_main == NULL)
            return FAILURE;

        strcpy(new_main->word, word);

        new_main->file_count = 1;
        new_main->link = NULL;
        new_main->sub_link = NULL;

        // Insert main node at beginning
        new_main->link = hash_table[index];
        hash_table[index] = new_main;

        // Create first subnode
        SubNode *new_sub = malloc(sizeof(SubNode));

        if (new_sub == NULL)
            return FAILURE;

        strcpy(new_sub->file_name, filename);

        new_sub->word_count = 1;
        new_sub->link = NULL;

        new_main->sub_link = new_sub;

        return SUCCESS;
    }

    // Word already exists: search filename
    SubNode *sub = temp->sub_link;

    while (sub != NULL)
    {
        if (strcmp(sub->file_name, filename) == 0)
        {
            sub->word_count++;
            return SUCCESS;
        }

        sub = sub->link;
    }

    // Word exists but filename is new
    SubNode *new_sub = malloc(sizeof(SubNode));

    if (new_sub == NULL)
        return FAILURE;

    strcpy(new_sub->file_name, filename);

    new_sub->word_count = 1;
    new_sub->link = NULL;

    // Insert subnode at beginning
    new_sub->link = temp->sub_link;
    temp->sub_link = new_sub;

    temp->file_count++;

    return SUCCESS;
}