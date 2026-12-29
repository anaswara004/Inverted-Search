
#ifndef APC_H
#define APC_H

#define SUCCESS 1
#define FAILURE 0

typedef struct file
{
    char filename[30];
    struct file *link;
}flist;

typedef struct subnode
{
    int wordcount;
    char filename[30];
    struct subnode *link;
}subnode_t;

typedef struct mainnode
{
    int filecount;
    char word[30];
    subnode_t *sublink;
    struct mainnode *link;
}mainnode_t;


void validate_file(flist **head, char *argv[]);

int create_database(flist **head, mainnode_t *arr[]);

int check_file_extn(char *filename);

int file_exists(char *filename);

int is_file_empty(char *filename);

int duplicate(flist **head, char *filename);

int insert_at_last(flist **head, char* filename);

int create_database(flist **head, mainnode_t *arr[]);

int get_index(char *word);

int insert_main_node(mainnode_t **head, char *word, char *filename);

int update(mainnode_t **head, char *word, char *filename);

int insert_sub_node(mainnode_t *m_temp, char *filename);

void display_database(mainnode_t *arr[]);

int search_database(mainnode_t *arr[]);

int save_database(mainnode_t *arr[]);

int validate_save_file(char *filename);

int store_to_database(mainnode_t *arr[], char *filename);

int update_database(flist **head, mainnode_t *arr[]);

void delete_matching_files(flist **head, flist *update_list);

int insert_update_file(flist **head, char *filename);

#endif