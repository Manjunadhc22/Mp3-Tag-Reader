#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp3_header.h"

void edit_mp3_tag(const char *option, const char *new_value, const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        printf("Error: Unable to open file\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    long fsize = ftell(fp);
    rewind(fp);

    unsigned char *buffer = malloc(fsize);
    fread(buffer, 1, fsize, fp);
    fclose(fp);

    char *frame_id = NULL;

    if (!strcmp(option, "-t")) 
    {
        frame_id = "TIT2";
    }

    else if (!strcmp(option, "-a")) 
    {
        frame_id = "TPE1"; 
    }

    else if (!strcmp(option, "-A")) 
    {
        frame_id = "TALB"; 
    }

    else if (!strcmp(option, "-y")) 
    {
        frame_id = "TYER"; 
    }

    else if (!strcmp(option, "-c")) 
    {
        frame_id = "COMM"; 
    }

    else
    {
        printf("Invalid edit option.\n");
        free(buffer);
        return;
    }

    long pos = 10; 
    int found = 0;

    while (pos < fsize - 10)
    {
        if (!strncmp((char *)&buffer[pos], frame_id, 4))  
        {
            found = 1;

            int frame_size = (buffer[pos+4] << 24) | (buffer[pos+5] << 16) | (buffer[pos+6] << 8) | buffer[pos+7];

            printf("Old frame found. Updating tag...\n");

            unsigned char *new_frame = calloc(frame_size + 1000, 1);
            memcpy(new_frame, frame_id, 4);

            int new_len;

            if (!strcmp(frame_id, "COMM"))
            {
                new_frame[10] = 0x00;
                new_frame[11] = 'e';
                new_frame[12] = 'n';
                new_frame[13] = 'g';
                new_frame[14] = '\0';

                strcpy((char *)&new_frame[15], new_value);
                new_len = strlen(new_value) + 5;
            }
            else
            {
                new_frame[10] = 0x00;
                strcpy((char *)&new_frame[11], new_value);
                new_len = strlen(new_value) + 1;
            }

            new_frame[4] = (new_len >> 24) & 0xFF;
            new_frame[5] = (new_len >> 16) & 0xFF;
            new_frame[6] = (new_len >> 8) & 0xFF;
            new_frame[7] = new_len & 0xFF;

            memmove(&buffer[pos + new_len + 10], &buffer[pos + frame_size + 10], fsize - (pos + frame_size + 10));
            memcpy(&buffer[pos], new_frame, new_len + 10);

            fsize = fsize - frame_size + new_len;

            fp = fopen(filename, "wb");
            fwrite(buffer, 1, fsize, fp);
            fclose(fp);

            printf("Tag updated successfully!\n");

            free(new_frame);
            free(buffer);
            return;
        }

        int size = (buffer[pos+4] << 24) | (buffer[pos+5] << 16) | (buffer[pos+6] << 8) | buffer[pos+7];

        if (size <= 0 || size > 100000) 
        {
            break;
        }

        pos += size + 10;
    }

    if (!found)
    {
        printf("Tag frame not found.\n");
    }

    free(buffer);
}