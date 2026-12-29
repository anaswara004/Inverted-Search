#include "inv_search.h"
#include <stdio.h>
#include <string.h>


int search_database(mainnode_t *arr[])
{
    char word[30];
    printf("Enter a word to search : ");
    scanf("%29s",word);

    int index=get_index(word);

    mainnode_t *mtemp=arr[index];
    while(mtemp)
    {
        if(strcmp(mtemp->word,word)==0)
        {
            printf("Word %s is present in %d files.\n",word,mtemp->filecount);

            subnode_t *stemp = mtemp->sublink;

            while (stemp)
            {
                printf("%s : %d\n",stemp->filename, stemp->wordcount);
                stemp = stemp->link;
            }
            return SUCCESS;
        }
        mtemp = mtemp->link;
    }
    return FAILURE;
}


