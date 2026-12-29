#include "inv_search.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void validate_file(flist **head, char *argv[])
{
    int i=1;

    while(argv[i] != NULL)
    {
        if(check_file_extn(argv[i])==SUCCESS)
        {
            if(file_exists(argv[i])==SUCCESS)
            {
                int empty=is_file_empty(argv[i]);
                if(empty == FAILURE)
                {
                    if(!duplicate(head, argv[i]))
                    {
                        if(insert_at_last(head,argv[i]) != SUCCESS)
                        {
                            printf("Error : Insertion failure.\n");
                            return;
                        }
                        printf("File %s validated successfully.\n",argv[i]);
                    }
                    else
                    {
                        printf("File %s already exists in list.\n",argv[i]);
                    }
                }
                else
                {
                    printf("File %s is empty.\n",argv[i]);
                }
            }
            else
            {
                printf("File %s does not exist.\n",argv[i]);
            }
        }
        else
        {
            printf("File extension must be '.txt'\n");
        }
        i++;
    }
}

int check_file_extn(char *filename)
{
    //Check if file extension is ".txt"
    char *ptr=strrchr(filename,'.');

    if(ptr!= NULL && strcmp(ptr,".txt")==0)
      return SUCCESS;

    return FAILURE;
}

int file_exists(char *filename)
{
    FILE *fptr=fopen(filename,"r");

    if(fptr != NULL)
    {
        fclose(fptr);
        return SUCCESS;
    }

    return FAILURE;
}

int is_file_empty(char *filename)
{
    FILE *fptr=fopen(filename,"r");

    if(fptr==NULL)
    {
        return FAILURE;
    }

    fseek(fptr,0,SEEK_END);

    if(ftell(fptr)==0)
    {
        fclose(fptr);
        return SUCCESS;   //File is empty 
    }

    //File is not empty
    fclose(fptr);
    return FAILURE;
}

int duplicate(flist **head, char *filename)
{
    flist *temp=*head;
    while(temp)
    {
        if(strcmp(temp->filename,filename)==0)
        {
            return SUCCESS;
        }
        temp=temp->link;
    }
    return FAILURE;   //not duplicate
}

int insert_at_last(flist **head, char* filename)
{
    flist *new=malloc(sizeof(flist));
   
    if(!new)
    return FAILURE;

    if(strlen(filename) >= sizeof(new->filename))
    {
      free(new);
      return FAILURE;
    }

    strcpy(new->filename,filename);
    new->link=NULL;
    
    if(*head==NULL)
    {
        *head=new;
        return SUCCESS;
    }
    
    flist *temp=*head;
    while(temp->link != NULL)
    {
        temp=temp->link;
    }
    
    temp->link=new;
    return SUCCESS;
}