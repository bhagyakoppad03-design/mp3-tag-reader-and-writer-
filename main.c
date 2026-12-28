#include <stdio.h>
#include <string.h>
#include "view.h"
#include "edit.h"
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if(validate_arguement(argc, argv) == failure)
    {
        print_usage();
        return 0;
    }
    if(strcmp(argv[1], "--help") == 0)
    {
        if(argc == 2)
        {
            print_help();
            return success;
        }
        else
        {
            return failure;
        }
    }
    else if(strcmp(argv[1], "-v") == 0)
    {
        if(argc != 3)
        {
            print_usage();
            return 0;
        }
        else
        {
            printf("==========Details of the Song==========\n");
            
            if(view_details(argv[2]) == failure)
            {
                printf("Failed to fetch details.\n");
                return 0;
            }
        }
    }
    else if(strcmp(argv[1], "-e") == 0)
    {
        if(argc != 5)
        {
            print_usage();
            return 0;
        }
        else 
        {
            printf("==========Edited Details of the Song==========\n");
            if(edit_details(argv) == failure)
            {
                printf("Failed to edit details\n");
                return 0;
            }
            printf("Edited successfully....\n");
            printf("To view Use command : ./a.out -v duplicate.mp3\n");
        }
    }

    else
    {
        print_usage();
    }

    return 0;
}