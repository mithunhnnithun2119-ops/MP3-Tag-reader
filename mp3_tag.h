#ifndef MP3_TAG_H          
#define MP3_TAG_H

#include <stdio.h>        

// Operation result type
typedef enum
{
    e_success,             // Operation successful
    e_failure              // Operation failed
} Operation;

// Operation type
typedef enum
{
    e_view,                // View tag operation
    e_edit,                // Edit tag operation
    e_help,                // Help operation
    e_unsupported          // Unsupported operation
} Tag;

// MP3 frame structure
typedef struct
{
    char frame_id[5];      // Frame ID (e.g., TIT2, TPE1)
    unsigned int size;     // Size of frame data
    char flags[2];         // Frame flags
    char *data;            // Pointer to frame data
} MP3Tag;

// Function prototypes
void view_tag(FILE *mp3_ptr);                     // View MP3 tags
int edit_tag(FILE *mp3_ptr, int argc, char *argv[]); // Edit MP3 tags
Tag check(char *symbol);                          // Check operation type

#endif                   
