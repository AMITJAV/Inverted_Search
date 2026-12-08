#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1
#define SIZE 27
#define MAX_FILES 100

typedef struct sub_node
{
    int word_count;
    char file_name[50];
    struct sub_node *link;
} SubNode;

typedef struct main_node
{
    int file_count;
    char word[50];
    struct main_node *link;
    SubNode *sub_link;
} MainNode;

typedef struct
{
    char file_name[50];
} FileInfo;

/* Function declarations */

int create_database(FileInfo files[], int file_count,MainNode *hash_table[]);

int display_database(MainNode *hash_table[]);

int search_database(MainNode *hash_table[], char *word);

int save_database(MainNode *hash_table[]);

int update_database(MainNode *hash_table[]);

int read_and_validate_files(int argc, char *argv[], FileInfo files[]);

int insert_word(char *word, char *filename,MainNode *hash_table[]);

void free_database(MainNode *hash_table[]);


#endif