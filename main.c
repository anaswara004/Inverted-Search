#include<stdio.h>
#include  "inv_search.h"

int main(int argc, char *argv[])
{
    if(argc<2)
    {
        printf("Insufficient Command Line arguments.\n");
        return FAILURE;
    }

    flist *head=NULL;

    validate_file(&head, argv);

    int create_flag = 0;
    int update_flag = 0;

    mainnode_t *arr[27]={NULL};

    int choice;

    do{
        printf("1. Create database\n2. Display\n3. Search\n4. Update\n5. Save\n6. Exit\n");
        printf("Enter the choice : ");
        if(scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Enter a number.\n");
            while(getchar() != '\n');
            continue;
        }

        switch(choice)
        {
            case 1:
            {
                if(create_flag == 1)
                {
                    printf("Database already created.\n");
                    break;
                }

                if(create_database(&head, arr)==SUCCESS)
                {
                    create_flag=1;
                    printf("Database created successfully.\n");
                }
                else
                {
                    printf("Error : Database creation failed.\n");
                }
                break;
            }

            case 2:
            {
               display_database(arr);
               break;
            }

            case 3:
            {
               if(search_database(arr)!=SUCCESS)
               {
                    printf("Error : Word not found.\n");
               }
               break;
            }

            case 4:
            {
                 if(update_flag == 1)
                {
                    printf("Database already updated.\n");
                    break;
                }
                if(create_flag == 1)
                {
                    printf("Database already created. Cannot update now.\n");
                    break;
                }


               if(update_database(&head,arr)==SUCCESS)
               {
                    update_flag=1;
                    printf("Database updated successfully.\n");
               }
               else
               {
                    printf("Error : Database updation failed.\n");
               }
               break;
            }
             
            case 5:
            {
               if(save_database(arr)==SUCCESS)
               {
                    printf("Database saved successfully.\n");
               }
               else
               {
                    printf("Error : Saving failed.\n");
               }
               break;
            }

            case 6:
            {
                break;
            }
            
            default:
            {
                printf("Enter a valid choice !\n");
            }
        }

    }while(choice != 6);
    
    return 0;
}