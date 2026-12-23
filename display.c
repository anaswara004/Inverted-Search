
#include "inv_search.h"
#include <stdio.h>

void display_database(mainnode_t *arr[])
{
    printf("\n%-10s %-20s %-12s %-20s %-10s\n",
           "Index", "Word", "Filecount", "Filename", "Wordcount");

    printf("--------------------------------------------------------------------------\n");

    for(int i = 0; i < 27; i++)
    {
        mainnode_t *m_temp = arr[i];

        while(m_temp != NULL)
        {
            subnode_t *s_temp = m_temp->sublink;

            while(s_temp != NULL)
            {
                printf("%-10d %-20s %-12d %-20s %-10d\n",
                       i,
                       m_temp->word,
                       m_temp->filecount,
                       s_temp->filename,
                       s_temp->wordcount);

                s_temp = s_temp->link;
            }

            m_temp = m_temp->link;
        }
    }

    printf("--------------------------------------------------------------------------\n");
}
