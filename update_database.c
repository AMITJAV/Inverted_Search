#include "main.h"
#include <limits.h>
#include <errno.h>

// Convert string to integer safely
static int get_number(char *str, int *value)
{
    char *end;
    errno = 0;

    long num = strtol(str, &end, 10);

    if (str == end || *end != '\0' ||errno == ERANGE || num < 0 || num > INT_MAX)
        return FAILURE;

    *value = (int)num;
    return SUCCESS;
}

// Validate one backup record
static int validate_record(char *line)
{
    char *fields[3 + (2 * MAX_FILES)];
    int field_count = 0;
    int index, file_count, word_count;

    // Remove newline
    line[strcspn(line, "\r\n")] = '\0';

    int len = strlen(line);

    if (len < 2 || line[0] != '#' || line[len - 1] != '#')
        return FAILURE;

    line[len - 1] = '\0';

    char *body = line + 1;
    int body_len = strlen(body);

    if (body_len == 0 || body[body_len - 1] != ';')
        return FAILURE;

    body[body_len - 1] = '\0';

    // Split while preserving empty fields
    fields[field_count++] = body;

    for (char *p = body; *p; p++)
    {
        if (*p == ';')
        {
            *p = '\0';

            if (field_count >= 3 + (2 * MAX_FILES))
                return FAILURE;

            fields[field_count++] = p + 1;
        }
    }

    // Check empty fields
    for (int i = 0; i < field_count; i++)
    {
        if (fields[i][0] == '\0')
            return FAILURE;
    }

    // Validate hash index
    if (get_number(fields[0], &index) == FAILURE ||index >= SIZE)
        return FAILURE;

    // Validate word
    if (strlen(fields[1]) >= 50)
        return FAILURE;

    // Validate file count
    if (get_number(fields[2], &file_count) == FAILURE ||file_count <= 0 || file_count > MAX_FILES)
        return FAILURE;

    // Check expected number of fields
    if (field_count != 3 + (2 * file_count))
        return FAILURE;

    // Validate filename and word count pairs
    for (int i = 0; i < file_count; i++)
    {
        int pos = 3 + (2 * i);

        if (strlen(fields[pos]) >= 50)
            return FAILURE;

        if (get_number(fields[pos + 1], &word_count) == FAILURE ||word_count <= 0)
            return FAILURE;
    }

    return SUCCESS;
}

// Free temporary hash table
static void free_table(MainNode *table[])
{
    for (int i = 0; i < SIZE; i++)
    {
        MainNode *main = table[i];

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

        table[i] = NULL;
    }
}

int update_database(MainNode *hash_table[])
{
    FILE *fp = fopen("backup.txt", "r");

    if (fp == NULL)
    {
        printf("ERROR: backup.txt not found\n");
        return FAILURE;
    }

    // Ensure original database is empty
    for (int i = 0; i < SIZE; i++)
    {
        if (hash_table[i] != NULL)
        {
            printf("INFO: Database already contains data\n");
            fclose(fp);
            return FAILURE;
        }
    }

    char line[4096];
    int record_count = 0;

    // PASS 1: Validate complete backup
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (validate_record(line) == FAILURE)
        {
            printf("ERROR: Invalid backup record found\n");
            fclose(fp);
            return FAILURE;
        }

        record_count++;
    }

    fclose(fp);

    if (record_count == 0)
    {
        printf("INFO: Backup file is empty\n");
        return FAILURE;
    }

    // Temporary hash table
    MainNode *temp_table[SIZE] = {NULL};

    // PASS 2: Reconstruct database
    fp = fopen("backup.txt", "r");

    if (fp == NULL)
        return FAILURE;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        //validate_record(line);

        // Remove record delimiters
        line[strcspn(line, "\r\n")] = '\0';
        line[strlen(line) - 1] = '\0';

        char *body = line + 1;
        body[strlen(body) - 1] = '\0';

        char *token = strtok(body, ";");

        int index = atoi(token);

        token = strtok(NULL, ";");

        MainNode *new_main = malloc(sizeof(MainNode));

        if (new_main == NULL)
            goto error;

        strcpy(new_main->word, token);

        token = strtok(NULL, ";");

        new_main->file_count = atoi(token);
        new_main->link = NULL;
        new_main->sub_link = NULL;

        SubNode *tail = NULL;

        for (int i = 0; i < new_main->file_count; i++)
        {
            char *filename = strtok(NULL, ";");
            char *count = strtok(NULL, ";");

            SubNode *new_sub = malloc(sizeof(SubNode));

            if (new_sub == NULL)
            {
                SubNode *sub = new_main->sub_link;

                while (sub != NULL)
                {
                    SubNode *temp = sub;
                    sub = sub->link;
                    free(temp);
                }

                free(new_main);
                goto error;
            }

            strcpy(new_sub->file_name, filename);
            new_sub->word_count = atoi(count);
            new_sub->link = NULL;

            if (new_main->sub_link == NULL)
            {
                new_main->sub_link = new_sub;
                tail = new_sub;
            }
            else
            {
                tail->link = new_sub;
                tail = new_sub;
            }
        }

        // Insert into temporary hash table
        if (temp_table[index] == NULL)
        {
            temp_table[index] = new_main;
        }
        else
        {
            MainNode *temp = temp_table[index];

            while (temp->link != NULL)
                temp = temp->link;

            temp->link = new_main;
        }
    }

    fclose(fp);

    // Transfer temporary database to original table
    for (int i = 0; i < SIZE; i++)
    {
        hash_table[i] = temp_table[i];
        temp_table[i] = NULL;
    }

    printf("Database updated successfully!\n");
    return SUCCESS;

error:
    fclose(fp);
    free_table(temp_table);

    printf("ERROR: Memory allocation failed\n");
    return FAILURE;
}