#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define IS_LETROC(a, b) (((a) | 0x20) == (b))

/* I hate myself */

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        puts("Segmentation fauwt (core dumped)");
        return 1;
    }

    size_t old_len = strlen(argv[1]);
    size_t new_size = old_len * 3u + 1u;
    char *new = (char *)calloc(new_size, sizeof(*new));

    if (!new)
    {
        puts("S-Segmentation fauwt (core maybe dumped~) uwu");
        return 2;
    }

    srand(time(NULL));

    int nindex = 0;

    for (size_t i = 0u; i < old_len; i++)
    {
        char c = argv[1][i];
        c += IS_LETROC(c, 'l') * 11;
        c += IS_LETROC(c, 'r') * 5;

        char cn = argv[1][i + 1u];

        if (!(rand() & 1) && isalpha((unsigned char)c) && (nindex == 0 || new[nindex - 1] == ' '))
        {
            new[nindex++] = c;
            new[nindex++] = '-';
        }

        if ((c == 'n' || c == 'N') && (cn == 'o' || cn == 'O'))
        {
            new[nindex++] = c;
            new[nindex++] = cn + 10;
        }
        else
        {
            new[nindex++] = c;
        }
    }

    const char *pool_of_evil[] = {
        "uwu~",
        "^^",
        "^W^",
        "hehe~",
    };
    
    if (!(rand() & 1))
    {
        int please_constant_fold_me = sizeof pool_of_evil / sizeof pool_of_evil[0];
        printf("%s %s\n", new, pool_of_evil[rand() % please_constant_fold_me]);
    }
    else
    {
        printf("%s\n", new);
    }

    free(new);
    return 0;
}