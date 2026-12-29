#include "inv_search.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*
int update_databse(mainnode_t *arr[])
{
    char filename[30];

    printf("Enter filename : ");
    scanf("%29s",filename);

    
    if(check_file_extn(filename) == FAILURE)
    {
        printf("Invalid file name.\n");
        return FAILURE;
    }
    
   if(check_database_file(filename)==FAILURE)
   {   
        printf("Error : Not a database file.\n");
        return FAILURE;
   }

    if(restore_database(arr, filename) == FAILURE)
    {
        return FAILURE;
    }

    return SUCCESS;
}



int restore_database(mainnode_t *arr[], char *filename)
{
    FILE *fptr=fopen(filename,"r");

    if(fptr==NULL)
    {
        printf("Error : Failed to open file.\n");
        return FAILURE;
    }

    char buffer[200];
    
    while(fgets(buffer, sizeof(buffer), fptr) != NULL)
    {

        //get index
        char *token = strtok(buffer, "#;");
        
        if(token == NULL)
        continue;
        
        int index = atoi(token);

        if(index < 0 || index > 26)
        {
            fclose(fptr);
            return FAILURE;
        }

        //read word
        token = strtok(NULL, ";");
        if(token == NULL || strlen(token) >= 30)
        {
            fclose(fptr);
            return FAILURE;
        }

        mainnode_t *new = malloc(sizeof(mainnode_t));

        if(new == NULL)
        {
            fclose(fptr);
            return FAILURE;
        }

        strcpy(new->word, token);

        
        token = strtok(NULL, "#;\r\n");

        if(token == NULL)
        {
            free(new);
            fclose(fptr);
            return FAILURE;
        }

        new->filecount = atoi(token);

        new->mainlink = NULL;
        new->sublink = NULL;

        subnode_t *stail = NULL;

        for(int i = 0; i < new->filecount; i++)
        {
            token = strtok(NULL, "#;\r\n");

            if(token == NULL || strlen(token) >= 30)
            {
                fclose(fptr);
                return FAILURE;
            }

            subnode_t *snew = malloc(sizeof(subnode_t));

            if(snew == NULL)
            {
                fclose(fptr);
                return FAILURE;
            }

            strcpy(snew->filename, token);

            token = strtok(NULL, "#;\r\n");

            if(token == NULL)
            {
                free(snew);
                fclose(fptr);
                return FAILURE;
            }

            snew->wordcount = atoi(token);
            snew->link = NULL;

            
            if(new->sublink == NULL)
                new->sublink = snew;
            else
                stail->link = snew;

            stail = snew;

            if(insert_update_list(update_list, snew->filename) == FAILURE)
            {
                fclose(fptr);
                return FAILURE;
            }

        }
           
        if(arr[index] == NULL)
        {
            arr[index] = new;
        }
        else
        {
            mainnode_t *temp = arr[index];

            while(temp->mainlink != NULL)
                temp = temp->mainlink;

            temp->mainlink = new;
        }
    }

    fclose(fptr);

    return SUCCESS;
}
*/

int check_database_file(char *filename)
{
    FILE *fptr = fopen(filename, "r");

    if(fptr == NULL)
    {
        printf("Error : Failed to open file.\n");   
        return FAILURE;
    }
        

    char first, last;

    first = fgetc(fptr);

    if(first != '#')
    {
        fclose(fptr);
        return FAILURE;
    }

    fseek(fptr, -2, SEEK_END);

    last = fgetc(fptr);

    if(last != '#')
    {
        fclose(fptr);
        return FAILURE;
    }

    fclose(fptr);

    return SUCCESS;
}

/* Insert filename into update_list */
int insert_update_file(flist **head, char *filename)
{
    flist *temp = *head;

    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
            return SUCCESS;

        temp = temp->link;
    }

    flist *new = malloc(sizeof(flist));

    if (new == NULL)
        return FAILURE;

    strcpy(new->filename, filename);
    new->link = NULL;

    if (*head == NULL)
    {
        *head = new;
    }
    else
    {
        temp = *head;

        while (temp->link != NULL)
            temp = temp->link;

        temp->link = new;
    }

    return SUCCESS;
}


/* Delete matching files from original flist */
void delete_matching_files(flist **head, flist *update_list)
{
    flist *utemp = update_list;

    while (utemp != NULL)
    {
        flist *temp = *head;
        flist *prev = NULL;

        while (temp != NULL)
        {
            if (strcmp(temp->filename, utemp->filename) == 0)
            {
                if (prev == NULL)
                    *head = temp->link;
                else
                    prev->link = temp->link;

                free(temp);
                break;
            }

            prev = temp;
            temp = temp->link;
        }

        utemp = utemp->link;
    }
}


/* Update database */
int update_database(flist **head, mainnode_t *arr[])
{
    char filename[30];
    flist *update_list = NULL;

    printf("Enter filename : ");
    scanf("%29s", filename);

    if (check_file_extn(filename) == FAILURE)
    {
        printf("Invalid file name.\n");
        return FAILURE;
    }

    if (check_database_file(filename) == FAILURE)
    {
        printf("Error : Not a database file.\n");
        return FAILURE;
    }

    FILE *fptr = fopen(filename, "r");

    if (fptr == NULL)
        return FAILURE;

    char buffer[1024];

    /* Read saved database */
    while (fgets(buffer, sizeof(buffer), fptr) != NULL)
    {
        char *token = strtok(buffer, "#;\n");

        if (token == NULL)
            continue;

        int index = atoi(token);

        if (index < 0 || index >= 27)
        {
            fclose(fptr);
            return FAILURE;
        }

        /* Extract word */
        token = strtok(NULL, "#;\n");

        if (token == NULL || strlen(token) >= 30)
        {
            fclose(fptr);
            return FAILURE;
        }

        mainnode_t *new_main = malloc(sizeof(mainnode_t));

        if (new_main == NULL)
        {
            fclose(fptr);
            return FAILURE;
        }

        strcpy(new_main->word, token);

        /* Extract filecount */
        token = strtok(NULL, "#;\n");

        if (token == NULL)
        {
            free(new_main);
            fclose(fptr);
            return FAILURE;
        }

        new_main->filecount = atoi(token);
        new_main->link = NULL;
        new_main->sublink = NULL;

        subnode_t *last_sub = NULL;

        /* Create subnodes */
        for (int i = 0; i < new_main->filecount; i++)
        {
            token = strtok(NULL, "#;\n");

            if (token == NULL || strlen(token) >= 30)
            {
                fclose(fptr);
                return FAILURE;
            }

            subnode_t *new_sub = malloc(sizeof(subnode_t));

            if (new_sub == NULL)
            {
                fclose(fptr);
                return FAILURE;
            }

            strcpy(new_sub->filename, token);

            token = strtok(NULL, "#;\n");

            if (token == NULL)
            {
                free(new_sub);
                fclose(fptr);
                return FAILURE;
            }

            new_sub->wordcount = atoi(token);
            new_sub->link = NULL;

            if (new_main->sublink == NULL)
                new_main->sublink = new_sub;
            else
                last_sub->link = new_sub;

            last_sub = new_sub;

            /* Store filename in update_list */
            if (insert_update_file(&update_list,
                                   new_sub->filename) == FAILURE)
            {
                fclose(fptr);
                return FAILURE;
            }
        }

        /* Insert main node into corresponding index */
        if (arr[index] == NULL)
        {
            arr[index] = new_main;
        }
        else
        {
            mainnode_t *temp = arr[index];

            while (temp->link != NULL)
                temp = temp->link;

            temp->link = new_main;
        }
    }

    fclose(fptr);

    /* Compare update_list with original flist */
    delete_matching_files(head, update_list);

    /* Free update_list */
    while (update_list != NULL)
    {
        flist *temp = update_list;
        update_list = update_list->link;
        free(temp);
    }

    return SUCCESS;
}