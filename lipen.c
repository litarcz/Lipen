//clang lipen.c -o lipen && ./lipen

#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{
    FILE *fptr = NULL;

    if (argc < 2)
    {
        fprintf(stderr, "usage: %s <filename> [-c] <contents>\n", argv[0]);
        return 1;
    }

    fptr = fopen(argv[1], "a");

    if (fptr == NULL)
    {
        perror("fopen");
        return 1;
    }

    for (int i = 2; i < argc; i++)
    {
        if (strcmp(argv[i], "-c") == 0)
        {
            if (i + 1 >= argc)
            {
                fprintf(stderr, "Missing contents after -c\n");
                fclose(fptr);
                return 1;
            }

            fprintf(fptr, "%s", argv[++i]);
        }
        else
        {
            fprintf(stderr, "Unknown argument: %s\n", argv[i]);
            fclose(fptr);
            return 1;
        }
    }

    fclose(fptr);

    return 0;
}