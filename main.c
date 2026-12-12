/*
NAME: SUGURI SRIKANTH
BATCH ID: 26015_B
DATE: 04/12/2026

DESCRIPTION:
Inverted Search

Inverted Search is a C programming project used to search for words
in multiple text files. It creates a database containing words,
file names, and word counts.

The project allows users to create, display, search, save, and
update the database.

Technologies Used:
C, Structures, Pointers, Hash Tables, Linked Lists,
Dynamic Memory Allocation, and File Handling.
*/

#include "ins.h"


int main(int argc,char *argv[])
{
    hash_t arr[27];
    create_hashtable(arr,27);
    Dlist *head=NULL;
    Dlist *tail=NULL;
    validate_arguments(argc,argv,&head,&tail);

    while(1)
    {
        printf("Menu For Selecting\n");

        printf("1.Crete Database\n");

        printf("2.Display Database\n");

        printf("3.Search Database\n");

        printf("4.Save Database\n");

        printf("5.Update Database\n");

        printf("6.Exit\n");
        int choice;
        printf("Enter the Choice:");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
            if(create_database(&head,&tail,arr,27) == SUCCESS)
            {
                printf("Database created successfully\n");
            }
            else
            {
                printf("Database creation failed\n");
            }
            break;
            case 2:
            if(display_database(arr,27)==SUCCESS)
            {
                printf("Database Displayed Successfiully\n");
            }
            else
            {
                printf("Database is Empty\n");

            }
            break;
            case 3:
            char target[30];
            printf("Enter The Word:");
            scanf("%s",target);
            int res=search_database(arr,target);
            if(res)
            {
                printf("DATA FOUND SUCCESSFULLY\n");
            }
            else
            {
                printf("DATA NOT FOUND\n");
            }
            break;
            case 4:
            if(save_database(arr,27)==SUCCESS)
            {
                printf("Database Save SuccessFully\n");
            }
            else
            {
                printf("Database Not Saved\n");
            }
            break;
            case 5:
            if(update_database(arr, 27) == SUCCESS)
            {
                printf("Database updated successfully\n");
            }
            else
            {
                printf("Database update failed\n");
            }
            break;
            case 6:
            printf("Exiting.....\n");
            return 0;
            default:
            printf("Invalid Input\n");
        }
    }
}


