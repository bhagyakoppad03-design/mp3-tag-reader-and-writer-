#include <stdio.h>
#include <string.h>
#include "edit.h"
#include "view.h"

status edit_details(char **argv)
{
    if(open_edit_files(argv) == failure)
    {
        printf("File opening failed\n");
        return failure;
    }
    return success;
}

status open_edit_files(char **argv)
{
    FILE *fptr = fopen(argv[4], "rb");
    FILE *eptr = fopen("duplicate.mp3", "wb");

    if(!fptr)
    {
        perror("Error in opening file\n");
        return failure;
    }
    if(!eptr)
    {
        perror("Error in opening file\n");
        return failure;
    }

    char *str_op;
    if(strcmp(argv[2], "-a") == 0)
    {
        str_op =  "TPE1";
    }
    else if(strcmp(argv[2], "-A") == 0)
    {
        str_op = "TALB";
    }
    else if(strcmp(argv[2], "-t")== 0)
    {
        str_op = "TIT2";
    }
    else if(strcmp(argv[2], "-y") == 0)
    {
        str_op = "TYER";
    }
    else if(strcmp(argv[2], "-c") == 0)
    {
        str_op = "TCON";
    }
    else if(strcmp(argv[2], "-C") == 0)
    {
        str_op = "TCOM";
    }
    else
    {
        return failure;
    }

    //printf("%s\n", str_op);

    if(strcmp(str_op, "failure") == 0)
    {
        printf("Invalid edit option\n");
        print_usage();
        return failure;
    }
    //reading first 10bytes
    char header[10];
    fread(header, 1, 10, fptr);
    fwrite(header, 1, 10, eptr);

    for(int i=0;i<6; i++)
    {
        unsigned char tag[5];
    
        fread(tag, 4, 1,fptr);
        tag[4] = '\0';
        //printf("%s\n",tag);
        if(data_to_duplicate(argv, str_op, tag, fptr, eptr) == success)
        {
            break;
        }
    }
    fclose(fptr);
    fclose(eptr);
    return success;
}


status data_to_duplicate(char **argv, char *str_op, char *tag, FILE *fptr, FILE *eptr)
{
    if(strcmp(tag, str_op) == 0)
    {
        fwrite(tag, 4, 1, eptr);

        int size;
        fread(&size, 4, 1, fptr);

        // converting to little endian
        char *nums = (char*) &size;
        char temps;

        temps = nums[0]; nums[0] = nums[3]; nums[3] = temps;
        temps = nums[1]; nums[1] = nums[2]; nums[2] = temps;

        int new_size_big = strlen(argv[3]);
        //convertint to big endian
        char *num = (char*) &new_size_big;
        char temp;

        temp = num[0]; num[0] = num[3]; num[3] = temp;
        temp = num[1]; num[1] = num[2]; num[2] = temp;

        int new_size_lit = strlen(argv[3]);

        fwrite(&new_size_big, 4, 1, eptr);

        unsigned char flags[2];
        fread(flags, 2, 1, fptr);
        fwrite(flags, 2, 1, eptr);

        unsigned char byte = 0;
        fread(&byte, 1, 1, fptr);
        fwrite(&byte, 1, 1, eptr);

        fwrite(argv[3], new_size_lit, 1, eptr);

        fseek(fptr, size, SEEK_CUR);

        // COPY REMAINING MP3 DATA
        unsigned char ch;
        while((fread(&ch, 1, 1, fptr)) == 1)
        {
            fwrite(&ch, 1, 1, eptr);
        }

        return success;
    }

    else
    {
        fwrite(tag, 1, 4, eptr);

        int size;
        fread(&size, 4, 1, fptr);   // read raw size
        fwrite(&size, 4, 1, eptr);  // write raw unchanged size

        char *num = (char*) &size;
        char temp;

        temp = num[0]; num[0] = num[3]; num[3] = temp;
        temp = num[1]; num[1] = num[2]; num[2] = temp;

        unsigned char flags[2];
        fread(flags, 2, 1, fptr);
        fwrite(flags, 2, 1, eptr);

        for(int i = 0; i < size; i++)
        {
            unsigned char ch;
            fread(&ch, 1, 1, fptr);
            fwrite(&ch, 1, 1, eptr);
        }

        return failure;
    }

}