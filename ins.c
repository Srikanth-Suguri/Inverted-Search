#include "ins.h"


void create_hashtable(hash_t *arr,int size)
{
    for(int i=0;i<size;i++)
    {
        arr[i].index=i;
        arr[i].main_node_link=NULL;
    }
}



void validate_arguments(int argc,char *argv[],Dlist **head,Dlist **tail)
{
    int i=1;
    while(argv[i]!=NULL)
    {
        int len = strlen(argv[i]);
        if(!(len>=4 && strcmp(argv[i]+len-4,".txt")==0))
        {
           printf("%s is an invalid file\n", argv[i]);
           i++;
           continue;
        }
        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL)
        {
            printf("%s : File not present\n", argv[i]);
            i++;
            continue;
        }
        

        fseek(fp, 0,SEEK_END);
        if (ftell(fp) == 0)
        {
            printf("%s is an empty file\n",argv[i]);
            fclose(fp);
            i++;
            continue;
        }
        fclose(fp);

        

        if (check_duplicates_files(argc, argv, i) == FAILURE)
        {
            printf("%s is a duplicate file\n", argv[i]);
            i++;
            continue;
        }

        insert_at_last(argv[i],head,tail);
        i++; 
    }
}



int check_duplicates_files(int argc, char *argv[],int pos)
{
    int i;

    for (i = 1; i < pos; i++)
    {
        if (strcmp(argv[i], argv[pos]) == 0)
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}



int create_database(Dlist **head,Dlist **tail,hash_t *arr,int size)
{
    Dlist *temp=*head;
    char word[30];
    int index;
    while(temp!=NULL)
    {
        FILE *fp = fopen(temp->file_name, "r");
        if(fp == NULL)
        {
            temp = temp->next;
            continue;
        }
        while (fscanf(fp, "%29s", word) == 1)
        {
            if(word[0]>='a' && word[0]<='z')
            {
                index=word[0]-97;
            }
            else if(word[0]>='A' && word[0]<='Z')
            {
                index=word[0]-65;
            } 
            else
            {
                index=26;
            }
            if(index >= size)
            {
                fclose(fp);
                return FAILURE;
            }
            if(arr[index].main_node_link==NULL)
            {
                main_t *main = malloc(sizeof(main_t));
                sub_t *sub = malloc(sizeof(sub_t));
                if(main == NULL || sub == NULL)
                {
                    free(main);
                    free(sub);
                    fclose(fp);
                    return FAILURE;
                }
                strcpy(main->word,word);
                main->file_count=1;
                main->sub_link=sub;
                main->main_link=NULL;

                sub->word_count=1;
                strcpy(sub->file_name,temp->file_name);
                sub->next_sub_link=NULL;
                arr[index].main_node_link=main;
            }
            else
            {
                main_t *main_temp = arr[index].main_node_link;
                main_t *prev = NULL;

                while(main_temp != NULL)
                {
                    if(strcmp(main_temp->word, word) == 0)
                    {
                        sub_t *sub_temp = main_temp->sub_link;
                        while(sub_temp!=NULL)
                        {
                            if(strcmp(sub_temp->file_name,temp->file_name)==0)
                            {
                                sub_temp->word_count++;
                                break;
                            }
                            sub_temp=sub_temp->next_sub_link;

                        }
                        if(sub_temp == NULL)
                        {
                            sub_t *sub = malloc(sizeof(sub_t));
                            if(sub==NULL)
                            {
                                fclose(fp);
                                return FAILURE;
                            }
                            sub->word_count = 1;
                            strcpy(sub->file_name,temp->file_name);
                            sub->next_sub_link = main_temp->sub_link;
                            
                            main_temp->sub_link = sub;

                            main_temp->file_count++;
                        }  
                        break;
                    }
                    prev = main_temp;
                    main_temp = main_temp->main_link;
                }
                if(main_temp == NULL)
                {
                    main_t *main = malloc(sizeof(main_t));
                    sub_t *sub = malloc(sizeof(sub_t));
                    if(main == NULL || sub == NULL)
                    {
                        free(main);
                        free(sub);
                        fclose(fp);
                        return FAILURE;
                    }

                    strcpy(main->word, word);
                    main->file_count = 1;
                    main->main_link = NULL;
                    main->sub_link = sub;

                    sub->word_count = 1;
                    strcpy(sub->file_name, temp->file_name);
                    sub->next_sub_link = NULL;

                    prev->main_link = main;
                }   
            }
        } 
        fclose(fp);
        temp = temp->next;
    }
    return SUCCESS;
}

int display_database(hash_t *arr,int size)
{
    int flag = 0;
    for(int i=0;i<size;i++)
    {
        if(arr[i].main_node_link!=NULL)
        {
            flag=1;
            main_t *temp=arr[i].main_node_link;
            while(temp!=NULL)
            {
                printf("\nIndex : %d\t Word : %s\t File Count : %d\n",i, temp->word, temp->file_count);
                printf("---------------------------------------------------\n");
                printf("%-20s %-15s\n", "File Name", "Word Count");
                sub_t *temp1=temp->sub_link;
                while(temp1!=NULL)
                {
                    printf("%-20s %-15d\n",temp1->file_name, temp1->word_count);
                    temp1 = temp1->next_sub_link;
                }
                temp = temp->main_link;
            }
            
        }
    }
    if(flag==1)
    {
        return SUCCESS;
    }
    else
    {
        return FAILURE;
    }
}


int insert_at_last(char *file ,Dlist **head, Dlist **tail)
{
    Dlist *new=malloc(sizeof(Dlist));
    if(new==NULL)
    {
        return FAILURE;
    }
    strcpy(new->file_name,file);
    new->next=NULL;
    new->prev=*tail;
    if(*head==NULL && *tail==NULL)
    {
        *head=*tail=new;
    }
    else
    {
        (*tail)->next=new;
        *tail=new;
    }
    return SUCCESS;
}




int search_database(hash_t *arr,char *target)
{
    int index;
    if(target == NULL || target[0] == '\0')
    {
        return FAILURE;
    }
    if(target[0]>='A' && target[0]<='Z')
    {
        index=target[0]-'A';
    }
    else if(target[0]>='a' && target[0]<='z')
    {
        index=target[0]-'a';   
    }
    else
    {
        index=26;
    }
    main_t *temp=arr[index].main_node_link;
    while(temp!=NULL)
    {
        if(strcmp(temp->word,target)==0)
        {
            printf("\nIndex : %d\t Word : %s\t File Count : %d\n",index, temp->word, temp->file_count);
            printf("---------------------------------------------------\n");
            printf("%-20s %-15s\n", "File Name", "Word Count");
            sub_t *temp1=temp->sub_link;
            while(temp1!=NULL)
            {
                 printf("%-20s %-15d\n",temp1->file_name, temp1->word_count);
                temp1=temp1->next_sub_link;
            }
            return SUCCESS;  
        }
        temp=temp->main_link;
    }
    return FAILURE;
    
}



int save_database(hash_t *arr, int size)
{
    FILE *fptr = fopen("save.txt", "w+");
    if(fptr == NULL)
    {
        return FAILURE;
    }
    fprintf(fptr, "#%s,%s,%s,%s,%s#\n","Index", "Word", "Filecount", "Filename", "Wordcount");
    for(int i = 0; i < size; i++)
    {
        if(arr[i].main_node_link != NULL)
        {
            main_t *main = arr[i].main_node_link;
            while(main != NULL)
            {
                fprintf(fptr, "#%d", i);
                fprintf(fptr, ",%s", main->word);
                fprintf(fptr, ",%d", main->file_count);
                sub_t *sub = main->sub_link;
                while(sub != NULL)
                {
                    fprintf(fptr, ",%s", sub->file_name);
                    fprintf(fptr, ",%d", sub->word_count);
                    sub = sub->next_sub_link;
                }
                fprintf(fptr, "#\n");
                main = main->main_link;
            }
        }
    }
    fclose(fptr);
    return SUCCESS;
}



int update_database(hash_t *arr, int size)
{
    int flag = 0;

    for(int i = 0; i < size; i++)
    {
        if(arr[i].main_node_link != NULL)
        {
            flag = 1;
            break;
        }
    }

    if(flag == 1)
    {
        printf("Database is already created\n");
        return FAILURE;
    }

    FILE *fp = fopen("save.txt", "r");

    if(fp == NULL)
    {
        printf("Backup file not found\n");
        return FAILURE;
    }

    char line[200];

    if(fgets(line, sizeof(line), fp) == NULL)
    {
        fclose(fp);
        return FAILURE;
    }

    while(fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        char *token = strtok(line, ",");
        if(token == NULL || token[0] != '#')
        {
            continue;
        }
        int index = atoi(token + 1);
        if(index < 0 || index >= size)
        {
            continue;
        }
        char *word = strtok(NULL, ",");
        if(word == NULL || strlen(word) >= sizeof(((main_t *)0)->word))
        {
            continue;
        }

        char *fc = strtok(NULL, ",");

        if(fc == NULL)
        {
            continue;
        }

        int file_count = atoi(fc);

        if(file_count <= 0)
        {
            continue;
        }

        main_t *main = malloc(sizeof(main_t));

        if(main == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        strcpy(main->word, word);
        main->file_count = file_count;
        main->main_link = NULL;
        main->sub_link = NULL;

        sub_t *prev = NULL;
        int count = 0;

        for(int i = 0; i < file_count; i++)
        {
            char *file_name = strtok(NULL, ",");
            char *wc = strtok(NULL, ",");

            if(file_name == NULL || wc == NULL)
            {
                break;
            }

            if(strlen(file_name) >= sizeof(((sub_t *)0)->file_name))
            {
                break;
            }

            sub_t *sub = malloc(sizeof(sub_t));

            if(sub == NULL)
            {
                sub_t *temp = main->sub_link;

                while(temp != NULL)
                {
                    sub_t *next = temp->next_sub_link;
                    free(temp);
                    temp = next;
                }

                free(main);
                fclose(fp);
                return FAILURE;
            }

            sub->word_count = atoi(wc);
            strcpy(sub->file_name, file_name);
            sub->next_sub_link = NULL;

            if(main->sub_link == NULL)
            {
                main->sub_link = sub;
            }
            else
            {
                prev->next_sub_link = sub;
            }

            prev = sub;
            count++;
        }

        if(count != file_count)
        {
            sub_t *temp = main->sub_link;

            while(temp != NULL)
            {
                sub_t *next = temp->next_sub_link;
                free(temp);
                temp = next;
            }

            free(main);
            continue;
        }

        if(arr[index].main_node_link == NULL)
        {
            arr[index].main_node_link = main;
        }
        else
        {
            main_t *main_temp = arr[index].main_node_link;
            main_t *prev = NULL;

            while(main_temp != NULL)
            {
                prev = main_temp;
                main_temp = main_temp->main_link;
            }

            prev->main_link = main;
        }
    }

    fclose(fp);

    return SUCCESS;
}




