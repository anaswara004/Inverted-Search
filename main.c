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

    mainnode_t *arr[27]={NULL};

    int choice;
    do{
        printf("1. Create database\n2. Display\n3. Search\n4. Update\n5. Save\n6. Exit\n");
        printf("Enter the choice : ");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
            {
                if(create_database(&head, arr)==FAILURE)
                {
                    printf("Error.\n");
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
               // search();
               break;
            }

            case 4:
            {
               // update();
               break;
            }
             
            case 5:
            {
               // save();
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