//clang lipen.c -o lipen && ./lipen

#include <stdio.h>
#include <string.h>

void print_escaped(FILE *fptr, const char *str)
{
    while (*str)
    {
        if (str[0] == '\\' && str[1] == 'n')
        {
            fputc('\n', fptr);
            str += 2;
        }
        else
        {
            fputc(*str, fptr);
            str++;
        }
    }
}

int main(int argc, char *argv[])
{
    FILE *fptr = NULL;
    const char *filename = NULL;
    const char *contents = NULL;

    if (argc < 2)
    {
        fprintf(stderr, "usage: %s <filename> [-c] <contents>\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-c") == 0)
        {
            if (i + 1 >= argc)
            {
                fprintf(stderr, "Missing argument: %s\n", argv[i]);
                return 1;
            }
            contents = argv[i+1];
            i++;
        }
        else
        {
            if (filename == NULL)
            {
                filename = argv[i];
            }
        }
    }

    if (filename != NULL)
    {
        fptr = fopen(filename, "a");
        if (contents != NULL)
        {
            print_escaped(fptr, contents);
        }
        fclose(fptr);
    }
    else
    {
        fprintf(stderr, "Missing argument: FILENAME\n");
        return 1;
    }
}
