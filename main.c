#include "main.h"

int main(int argc, char *argv[])
{
    MainNode *hash_table[SIZE] = {NULL};

    FileInfo files[MAX_FILES];

    int file_count = 0;
    int database_created = 0;

    if (argc > 1)
    {
        file_count = read_and_validate_files(argc, argv, files);
    }

    int choice;
    char word[50];

    while (1)
    {
        printf("\n--------------------------------\n");
        printf("       INVERTED SEARCH MENU     \n");
        printf("--------------------------------\n");

        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                if (database_created == 1){
       			printf("INFO: Database already created!\n");
				}
    			else if (file_count == 0){
        		printf("INFO: No input files available!\n");
    			}
    			else if (create_database(files, file_count,hash_table) == SUCCESS){
       			database_created = 1;
    			}
                break;

            case 2:
               if (database_created == 0)
        	   printf("INFO: Database is not created!\n");
    		   else
        	   display_database(hash_table);
            break;

            case 3:
                if (database_created == 0){
        		printf("INFO: Database is not created!\n");
			}else{
        		printf("Enter the word to search: ");
        		scanf("%49s", word);
        		search_database(hash_table, word);
			}
                break;

            case 4:
                if (database_created == 0)
        		printf("INFO: Database is not created!\n");
    			else
        		save_database(hash_table);
                break;

            case 5:
                 if (database_created == 1){
        		printf("INFO: Database already exists!\n");
			}
			else if (update_database(hash_table) == SUCCESS){
        	database_created = 1;
    		}
            break;

            case 6:
                free_database(hash_table);
                printf("Exiting Inverted Search...\n");
                return SUCCESS;

            default:
                printf("Invalid choice!\n");
        }
    }

    return SUCCESS;
}