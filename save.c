#include "inv_search.h"
#include <stdio.h>
#include <string.h>

int save_database(mainnode_t *arr[])
{
    char filename[30];
    printf("Enter : ");
    scanf("%29s",filename);

    if(check_file_extn(filename)==FAILURE)
    {
        printf("Invalid file name.\n");
        return FAILURE;
    }

    if(store_to_database(arr,filename)==FAILURE)
    {
        return FAILURE;
    }
    return SUCCESS;
}

int store_to_database(mainnode_t *arr[], char *filename)
{ 
    FILE *fptr = fopen(filename,"w");
    if(fptr==NULL)
    {
        printf("Error : fopen() failed.\n");
        return FAILURE;
    }

    for(int i = 0; i < 27; i++)
    {
        if(arr[i])
        {
            mainnode_t *m_temp = arr[i];

            while(m_temp != NULL)
            {
                fprintf(fptr, "#%d;%s;%d;",i, m_temp->word, m_temp->filecount);
                subnode_t *s_temp = m_temp->sublink;

                while(s_temp != NULL)
                {
                    fprintf(fptr,"%s;%d;",s_temp->filename,s_temp->wordcount);

                    s_temp = s_temp->link;
                }
                fprintf(fptr,"#\n");
                m_temp = m_temp->link;
            }
        }
    }

    fclose(fptr);
    return SUCCESS;

}