#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int big_to_little(unsigned char *size);

int editor(char *new_name, FILE *dp) // changing old name to new
{
    unsigned int new_name_size = strlen(new_name) + 1; // change in the size according to new contents
    unsigned char tag_buffer[4];
    unsigned char *p = (unsigned char *)&new_name_size; // to store address of new_name_size

    for (int i = 0; i < 4; i++)
    {
        tag_buffer[i] = p[3 - i]; // we are copying big endian to big endian only
    }

    unsigned char flags[2] = {0x00, 0x00};
    fwrite(tag_buffer, 1, 4, dp);
    fwrite(flags, 1, 2, dp);
    fputc(0x00, dp); // write encoding bit after flag
    fwrite(new_name, 1, strlen(new_name), dp);
}

int edit(char *ch, char *new_name, char *old_name)
{
    FILE *fp = fopen(old_name, "rb");      // sample.mp3
    FILE *dp = fopen("duplicate.mp3", "wb"); // duplicate.mp3

    unsigned char header_arr[10];

    if (fread(header_arr, sizeof(char), 10, fp) != 10) // read 10 bytes to header
    {
        printf("Invalid MP3 header\n");
        fclose(fp);
        fclose(dp);
        return 0;
    }

    fwrite(header_arr, 1, 10, dp); // written 10 bytes header to duplicate.mp3

    int choice = 0;
    while (1)
    {
        char tag1[5];
        if (fread(tag1, 1, 4, fp) != 4)
        {
            // printf("Cannot read tag\n");
            break;
        }
        tag1[4] = '\0';

        // for size of original contents
        unsigned char size[4];
        if (fread(size, sizeof(char), 4, fp) != 4)
        {
            printf("Cannot read size\n");
            break;
        }

        // for flag from source
        unsigned char flag[2];
        if (fread(flag, 1, 2, fp) != 2)
        {
            printf("Cannot read flag\n");
            break;
        }

        int little_size = big_to_little(size);
        unsigned char *data = malloc(little_size);

        if (data == NULL)
        {
            // printf("No file data\n");
            break;
        }

        fread(data, 1, little_size, fp);
        fwrite(tag1, 1, 4, dp);

        if ((strcmp(ch, "-t") == 0 && strcmp(tag1, "TIT2") == 0) || (strcmp(ch, "-a") == 0 && strcmp(tag1, "TPE1") == 0) || (strcmp(ch, "-A") == 0 && strcmp(tag1, "TALB") == 0) || (strcmp(ch, "-m") == 0 && strcmp(tag1, "TCON") == 0) || (strcmp(ch, "-y") == 0 && strcmp(tag1, "TYER") == 0) || (strcmp(ch, "-c") == 0 && strcmp(tag1, "COMM") == 0))
        {
            printf("Editing ---> %s\n", tag1);
            editor(new_name, dp);
        }
        else
        {
            fwrite(size, 1, 4, dp);
            fwrite(flag, 1, 2, dp);
            fwrite(data, 1, little_size, dp);
        }
        free(data); // free malloc data
    }

    unsigned char buffer[1024]; // large buffer to store remaining file data
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        fwrite(buffer, 1, bytes, dp);
    }
    fclose(fp);
    fclose(dp);
    remove("sample.mp3");
    rename("duplicate.mp3", "edited.mp3");

    printf("\033[1;32m✔ Edit complete!\033[0m Changes saved to \033[1;34medited_sample.mp3\033[0m\n");
    printf("\033[1;31m⚠ Changes will now take effect on #sample.mp3#\033[0m\n");

    return 0;
}

// big to little endian conversion function 
int big_to_little(unsigned char *size)
{
    unsigned int size_for_big_little = 0;
    char *ptr = (char *)&size_for_big_little; // to store size_for_big_little

    // copy big endian bytes to memory
    for (int i = 0; i < 4; i++)
    {
        ptr[i] = size[i]; // 00 00 00 2f -> 0000002f
    }
    for (int i = 0; i < 2; i++) // size / 2
    {
        char temp = ptr[i];
        ptr[i] = ptr[3 - i]; // size - i - 1(4 - 0 - 1)
        ptr[3 - i] = temp;
    }
    return size_for_big_little;
}