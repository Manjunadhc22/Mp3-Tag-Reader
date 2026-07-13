#include "mp3_header.h"

void view_mp3_tag(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        printf("Error: Unable to open file %s\n", filename);
        return;
    }

    char header[10];
    fread(header, 1, 10, fp);

    if (strncmp(header, "ID3", 3) != 0)
    {
        printf("Error: No ID3v2 Tag Found\n");
        fclose(fp);
        return;
    }

    int tag_size = ((header[6] & 0x7F) << 21) | ((header[7] & 0x7F) << 14) | ((header[8] & 0x7F) << 7) | (header[9] & 0x7F);

    printf("------------------------------------------------------\n");
    printf("              MP3 TAG INFORMATION\n");
    printf("------------------------------------------------------\n");

    int bytes_read = 0;
    while (bytes_read < tag_size)
    {
        char frame_header[10];
        if (fread(frame_header, 1, 10, fp) != 10)
            break;

        bytes_read += 10;

        if (frame_header[0] == 0)
            break;

        char id[5];
        memcpy(id, frame_header, 4);
        id[4] = '\0';

        int size = (frame_header[4] << 24) | (frame_header[5] << 16) | (frame_header[6] << 8) | frame_header[7];

        if (size <= 0 || size > 10000)
            break;

        char *data = malloc(size + 1);
        fread(data, 1, size, fp);
        bytes_read += size;
        data[size] = '\0';

        if (!strcmp(id, "TIT2")) 
        {
            printf("Title   : %s\n", data + 1);
        }

        else if (!strcmp(id, "TPE1")) 
        {
            printf("Artist  : %s\n", data + 1);
        }

        else if (!strcmp(id, "TALB")) 
        {
            printf("Album   : %s\n", data + 1);
        }

        else if (!strcmp(id, "TYER")) 
        {
            printf("Year    : %s\n", data + 1);
        }

        else if (!strcmp(id, "COMM"))
        {
            int offset = 4;
            while (offset < size && data[offset] != '\0')
            {
                offset++;
            }

            offset++;

            printf("Comment : %s\n", data + offset);
        }

        free(data);
    }

    printf("------------------------------------------------------\n");
    fclose(fp);
}
