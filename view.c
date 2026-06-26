#include "mp3_tag.h"
#include <string.h>
#include <stdlib.h>

void view_tag(FILE *mp3_ptr)
{
    fseek(mp3_ptr, 10, SEEK_SET);  // Skip 10-byte ID3 header

    char *tags_arr[6] = {"Title", "Artist", "Album", "Year", "Content type", "Comment"};  // Tag names

    for(int i = 0; i < 6; i++)  // Loop through 6 frames
    {
        MP3Tag tag;  // Frame structure
        unsigned char size_buf[4];  // Buffer for size

        fread(tag.frame_id, 1, 4, mp3_ptr);  // Read frame ID
        tag.frame_id[4] = '\0';  // Null terminate

        fread(size_buf, 1, 4, mp3_ptr);  // Read frame size

        tag.size = 0;  // Initialize size
        for(int j = 0; j < 4; j++)  // Convert big-endian size
            tag.size = (tag.size << 8) | size_buf[j];

        fread(tag.flags, 1, 2, mp3_ptr);  // Read flags

        tag.data = malloc(tag.size + 1);  // Allocate memory for data
        if(tag.data == NULL)
        {
            printf("Memory allocation failed\n");
            return;
        }

        fread(tag.data, 1, tag.size, mp3_ptr);  // Read frame data
        tag.data[tag.size] = '\0';  // Null terminate

        printf("%-13s : %-50s\n", tags_arr[i], tag.data + 1);  // Print tag (skip encoding byte)

        free(tag.data);  // Free allocated memory
    }
}

int edit_tag(FILE *mp3_ptr, int argc, char *argv[])
{
    FILE *temp_ptr = fopen("Temp.mp3", "wb");  // Create temp file
    if(temp_ptr == NULL)
    {
        printf("Temp file creation failed\n");
        fclose(mp3_ptr);
        return 1;
    }

    char *arr1[6] = {"-t","-A","-a","-y","-c","-C"};  // Options
    char *arr2[6] = {"TIT2","TPE1","TALB","TYER","TCON","COMM"};  // Frame IDs

    char user_tag[5] = {0};  // Store selected frame
    int found = 0;  // Flag

    for(int i = 0; i < 6; i++)  // Match user option
    {
        if(strcmp(arr1[i], argv[2]) == 0)
        {
            strncpy(user_tag, arr2[i], 4);  // Copy frame ID
            user_tag[4] = '\0';
            found = 1;
            break;
        }
    }

    if(found == 0)  // Invalid option
    {
        printf("Invalid edit option\n");
        fclose(mp3_ptr);
        fclose(temp_ptr);
        return 1;
    }

    char header[10];  // Header buffer
    fread(header, 1, 10, mp3_ptr);  // Read header
    fwrite(header, 1, 10, temp_ptr);  // Write header

    while(1)  // Process frames
    {
        MP3Tag tag;
        unsigned char size_buf[4];

        if(fread(tag.frame_id, 1, 4, mp3_ptr) != 4)  // Read frame ID
            break;

        if(tag.frame_id[0] == '\0')  // Stop at padding
            break;

        tag.frame_id[4] = '\0';

        fread(size_buf, 1, 4, mp3_ptr);  // Read size

        tag.size = 0;
        for(int i = 0; i < 4; i++)  // Convert size
            tag.size = (tag.size << 8) | size_buf[i];

        fread(tag.flags, 1, 2, mp3_ptr);  // Read flags

        if(strcmp(tag.frame_id, user_tag) == 0)  // If target frame
        {
            fwrite(tag.frame_id, 1, 4, temp_ptr);  // Write frame ID

            unsigned int new_size = strlen(argv[3]) + 1;  // New size
            unsigned char new_size_buf[4];
            unsigned int temp = new_size;

            for(int i = 3; i >= 0; i--)  // Convert to big-endian
            {
                new_size_buf[i] = temp & 0xFF;
                temp >>= 8;
            }

            fwrite(new_size_buf, 1, 4, temp_ptr);  // Write new size
            fwrite(tag.flags, 1, 2, temp_ptr);  // Write flags

            fputc(0x00, temp_ptr);  // Encoding byte
            fwrite(argv[3], 1, strlen(argv[3]), temp_ptr);  // Write new data

            fseek(mp3_ptr, tag.size, SEEK_CUR);  // Skip old data
        }
        else  // Copy other frames
        {
            fwrite(tag.frame_id, 1, 4, temp_ptr);
            fwrite(size_buf, 1, 4, temp_ptr);
            fwrite(tag.flags, 1, 2, temp_ptr);

            tag.data = malloc(tag.size);  // Allocate memory
            fread(tag.data, 1, tag.size, mp3_ptr);  // Read data
            fwrite(tag.data, 1, tag.size, temp_ptr);  // Write data
            free(tag.data);  // Free memory
        }
    }

    char ch;  // Buffer for audio data
    while(fread(&ch, 1, 1, mp3_ptr))  // Copy remaining audio
        fwrite(&ch, 1, 1, temp_ptr);

    fclose(mp3_ptr);  // Close original file
    fclose(temp_ptr);  // Close temp file

    remove(argv[4]);  // Delete original file
    rename("Temp.mp3", argv[4]);  // Rename temp file

    printf("Tag edited successfully\n");
    return 0;
}
