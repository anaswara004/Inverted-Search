#include "inv_search.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>


int create_database(flist **head, mainnode_t *arr[])
{
    flist *temp=*head;

    while(temp != NULL)
    {
        FILE *fptr=fopen(temp->filename,"r");

        if(fptr==NULL)
        {
            return FAILURE;
        }

        char buffer[30];
        while(fscanf(fptr, "%s",buffer) != EOF)
        {
           int index = get_index(buffer);

            if(arr[index]==NULL)
            {
                if(insert_main_node(&arr[index], buffer, temp->filename)==FAILURE)
                {
                    fclose(fptr);
                    return FAILURE;
                }
            }

            else
            {
                if(update_database(&arr[index], buffer, temp->filename)==FAILURE)
                {
                    fclose(fptr);
                    return FAILURE;
                }
            }
        }

        fclose(fptr);
        temp=temp->link;
    }
    return SUCCESS;
}

int get_index(char *word)
{
    if(isalpha(word[0]))
    return isupper(word[0]) ? word[0]%'A' : word[0]%'a';

    return 26;
}


int insert_main_node(mainnode_t **head, char *word, char *filename)
{
    mainnode_t *new_main=malloc(sizeof(mainnode_t));
    if(!new_main)
    {
        return FAILURE;
    }

    subnode_t *new_sub=malloc(sizeof(subnode_t));
    if(!new_sub)
    {
        free(new_main);
        return FAILURE;
    }


    strcpy(new_main->word,word);
    new_main->filecount=1;
    new_main->link=NULL;

    strcpy(new_sub->filename,filename);
    new_sub->wordcount=1;
    new_sub->link=NULL;
    
    new_main->sublink=new_sub;


    if(*head == NULL)
    {
        *head = new_main;
    }
    else
    {
        mainnode_t *temp = *head;

        while(temp->link != NULL)
            temp = temp->link;

        temp->link = new_main;
    }

    return SUCCESS;
}


int update_database(mainnode_t **head, char *word, char *filename)
{
    mainnode_t *mtemp = *head;

    /* Search for the word */
    while(mtemp != NULL)
    {
        if(strcmp(mtemp->word, word) == 0)
            break;

        mtemp = mtemp->link;
    }

    /* Word not found: insert new main node */
    if(mtemp == NULL)
        return insert_main_node(head, word, filename);

    /* Word found: search for filename */
    subnode_t *stemp = mtemp->sublink;

    while(stemp != NULL)
    {
        if(strcmp(stemp->filename, filename) == 0)
            break;

        stemp = stemp->link;
    }

    /* Same filename: increment word count */
    if(stemp != NULL)
    {
        stemp->wordcount++;
    }
    else
    {
        /* New filename: insert subnode */
        return insert_sub_node(mtemp, filename);
    }

    return SUCCESS;
}


int insert_sub_node(mainnode_t *m_temp, char *filename)
{
    subnode_t *new_sub = malloc(sizeof(subnode_t));

    if(new_sub == NULL)
        return FAILURE;

    strcpy(new_sub->filename, filename);
    new_sub->wordcount = 1;
    new_sub->link = NULL;

    subnode_t *temp = m_temp->sublink;

    while(temp->link != NULL)
        temp = temp->link;

    temp->link = new_sub;

    m_temp->filecount++;

    return SUCCESS;
}