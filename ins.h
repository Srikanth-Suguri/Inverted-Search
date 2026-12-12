#ifndef INS_H
#define INS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define SUCCESS 1
#define FAILURE 0
#define DATA_NOT_FOUND -1

typedef struct sub_node
{
    int word_count;
    char file_name[30];
    struct sub_node *next_sub_link;
}sub_t;



typedef struct main_node
{
    char word[30];
    int file_count;
    struct sub_node *sub_link;
    struct main_node *main_link;
}main_t;



typedef struct hash_table
{
    int index;
    struct main_node *main_node_link;
}hash_t;

typedef struct Node
{
    struct Node *prev;
    char file_name[30];
    struct Node *next;
}Dlist;



void create_hashtable(hash_t *arr,int size);
int create_database(Dlist **head,Dlist **tail,hash_t *arr,int size);
int check_duplicates_files(int argc, char *argv[],int pos);
void validate_arguments(int argc,char *argv[],Dlist **head,Dlist **tail);
int display_database(hash_t *arr,int size);
int insert_at_last(char *file ,Dlist **head, Dlist **tail);
int search_database(hash_t *arr,char *target);
int save_database(hash_t *arr,int size);
int update_database(hash_t *arr, int size);





#endif