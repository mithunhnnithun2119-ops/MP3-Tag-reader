/*
NAME : MITHUN HN
DATE : 28/02/2026
Description : This project is a Command Line MP3 Tag Editor developed in C to view and edit ID3 metadata of MP3 files.
 It supports operations like viewing tags, editing tags, and displaying help through command-line arguments.
 The program validates input arguments and checks for the “.mp3” file extension before processing. 
It uses structures and enums to manage MP3 frame data such as title, artist, album, and year. Overall, the project demonstrates file handling, string manipulation, and command-line processing in C.
*/



#include <stdio.h>          
#include <string.h>         
#include "mp3_tag.h"        

int main(int argc, char *argv[])
{
    if(argc < 2)            // Check minimum command line arguments
    {
        printf("Not enough CLA passed\n");  // Error message
        return 1;           // Exit with failure
    }

    // if yes store argument in oper
    Tag oper = check(argv[1]);  // Determine operation type

    // check operation type
    if(oper == e_view)      // If view operation
    {
        if(argc != 3)       // Validate argument count
        {
            printf("Follow below format to view : \n");
            printf("./a.out -v <filename>\n");
            return 1;
        }

        // Extension validation
        if(strstr(argv[2], ".mp3") == NULL)  // Check .mp3 extension
        {
            printf("Extension not present\n");
            return 1;
        }

        printf("Song Info : \n");

        /* OPEN MP3 FILE*/
        FILE *mp3_ptr = fopen(argv[2], "rb");  // Open file in read-binary mode
        if(mp3_ptr == NULL)
        {
            printf("File open failed\n");   // Error handling
            return 1;
        }

        view_tag(mp3_ptr);   // Call view function
        fclose(mp3_ptr);     // Close file
    }
    else if(oper == e_edit)  // If edit operation
    {
        if(argc != 5)        // Validate argument count
        {
            printf("Follow below format to edit tag : \n");
            printf("./a.out -e <tag> <new_data> <filename>\n");
            return 1;
        }

        if(strstr(argv[4], ".mp3") == NULL)  // Check .mp3 extension
        {
            printf("Extension not present\n");
            return 1;
        }

        /* OPEN MP3 FILE*/
        FILE *mp3_ptr = fopen(argv[4], "rb");  // Open file in read-binary mode
        if(mp3_ptr == NULL)
        {
            printf("File open failed\n");   // Error handling
            return 1;
        }

        edit_tag(mp3_ptr, argc, argv);  // Call edit function
    }
    else if(oper == e_help)  // If help operation
    {
        printf("Help Menu : \n");
        printf("-v --> View\n");
        printf("-e --> Edit\n  -t --> Edit title\n  -A --> Edit artist\n  -a --> Edit album\n  -y --> Edit year\n  -c --> Edit content\n  -C --> Edit composer\n");
    }
    else                    // If unsupported operation
    {
        printf("Unsupported operation\n");
    }
    return 0;               // Successful termination
}

// check it is for view or edit
Tag check(char *symbol)
{
    if(strcmp(symbol, "-v") == 0)   // Compare with -v
        return e_view;
    else if(strcmp(symbol, "-e") == 0)  // Compare with -e
        return e_edit;
    else if(strcmp(symbol, "-h") == 0)  // Compare with -h
        return e_help;
    else
        return e_unsupported;  // Unsupported operation
}
