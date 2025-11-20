#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void view(char *, char *);
int edit(char *, char *, char *);
void help();
void error();

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("\nEntered only one argument\n");
        error();
        return 0;
    }

    // ---------- VIEW ----------
    if (strcmp(argv[1], "-v") == 0)
    {
        if (argc < 3)
        {
            printf("\nEntered less than 3 arguments for VIEW\n");
            error();
            return 0;
        }

        printf("\033[1;36m\n-----------------------VIEW-----------------------\n\n\033[0m");
        view(argv[1], argv[2]);
        printf("\033[1;36m\n--------------------------------------------------\n\033[0m");
        return 1;
    }

    // ---------- EDIT ----------
    else if (strcmp(argv[1], "-e") == 0)
    {
        if (argc == 4)
        {
            // Only 4 arguments => show original data instead of editing
            printf("\033[1;32m\n-----------------------EDIT (VIEW ORIGINAL)-----------------------\n\n\033[0m");
            view(argv[2], argv[3]);
            return 1;
        }
        else if (argc < 5)
        {
            printf("\nEntered less than 5 arguments for EDIT\n");
            error();
            return 0;
        }

        printf("\033[1;31m\n-----------------------EDIT-----------------------\n\n\033[0m");
        edit(argv[2], argv[3], argv[4]);
        return 1;
    }

    // ---------- HELP ----------
    else if (strcmp(argv[1], "--help") == 0)
    {
        help();
        return 1;
    }

    // ---------- INVALID OPTION ----------
    else
    {
        error();
        return 0;
    }
}

void view(char *input1, char *input2) // input1  -v ,input2 sample.mp3
{
    FILE *fp = fopen(input2, "rb");

    fseek(fp, 10, SEEK_SET); // skip 10 bytes header

    int choice = 0;
    while (choice < 6)
    {                // to store the tag
        char tag[5]; // including null
        fread(tag, sizeof(char), 4, fp);
        tag[4] = '\0'; // end with null character for tag

        unsigned char size[4];
        fread(size, sizeof(char), 4, fp); // fetch size 4 bytes

        unsigned int size_for_big_little = 0;
        char *ptr = (char *)&size_for_big_little; // to store size_for_big_little

        for (int i = 0; i < 4; i++)
        {
            ptr[i] = size[i]; // 00 00 00 2f -> 0000002f
        }

        // big to little for size
        for (int i = 0; i < 2; i++) // size / 2
        {
            int temp = ptr[i];
            ptr[i] = ptr[3 - i]; // size - i - 1(4 - 0 - 1)
            ptr[3 - i] = temp;
        }

        // skip 2 bytes of flag
        fseek(fp, 2, SEEK_CUR);

        char *fp1 = malloc(size_for_big_little + 1); // a+1 to skip encoding null bit. A consists of size

        fread(fp1, sizeof(char), size_for_big_little, fp);

        printf("\033[1;33m%s:\033[0m ", tag);
        for (int i = 1; i < size_for_big_little; i++)
        {
            printf("%c", fp1[i]);
        }
        printf("\n");
        choice++;
    }
}

// Help function with color grading
void help(void)
{
    printf("\n\033[1;36m========================= HELP MENU =========================\033[0m\n");
    printf("\033[1;33mUsage:\033[0m  ./a.out [option] [arguments]\n\n");

    printf("\033[1;32mMain Options:\033[0m\n");
    printf("  \033[1;33m-v\033[0m   : View MP3 file contents\n");
    printf("  \033[1;33m-e\033[0m   : Edit MP3 file contents\n\n");

    printf("\033[1;32mEdit Sub-Options:\033[0m\n");
    printf("  \033[1;33m-t\033[0m   : Modify Title tag\n");
    printf("  \033[1;33m-a\033[0m   : Modify Artist tag\n");
    printf("  \033[1;33m-A\033[0m   : Modify Album tag\n");
    printf("  \033[1;33m-m\033[0m   : Modify Genre tag\n");
    printf("  \033[1;33m-y\033[0m   : Modify Year tag\n");
    printf("  \033[1;33m-c\033[0m   : Modify Comment tag\n\n");

    printf("\033[1;32mOther Options:\033[0m\n");
    printf("  \033[1;33m--help\033[0m : Show this help menu\n");

    printf("\n\033[1;36m=============================================================\033[0m\n\n");
}

// Error function with color grading
void error(void)
{
    printf("\n\033[1;31m----------------------- ERROR --------------------------\033[0m\n");
    printf("Usage:\n");
    printf("  \033[1;33m1.\033[0m  ./a.out -v <Src_mp3_file>\n");
    printf("      → View MP3 tag details\n\n");
    printf("  \033[1;33m2.\033[0m  ./a.out -e -t/-a/-A/-y/-m/-c <New_detail> <Src_mp3_file>\n");
    printf("      → Edit specific MP3 tag (title, artist, album, year, genre,comment)\n\n");
    printf("  \033[1;33m3.\033[0m  ./a.out --help\n");
    printf("      → Display help information\n");
    printf("\033[1;31m---------------------------------------------------------\033[0m\n\n");
}
