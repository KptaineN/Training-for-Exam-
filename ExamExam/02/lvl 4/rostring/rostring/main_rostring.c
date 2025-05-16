#include <unistd.h>

int write_word(char *start, char *end)
{
    while (start < end)
    {
        write(1, start, 1);
        start++;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    char *start;
    char *end;
    int first_word = 0;
    if (argc > 1)
    {
        int i = 0;
        int j = 0;
        while (argv[1][i] == ' ' || (argv[1][i] >= 9 && argv[1][i] <= 13))
            i++;
        start = &argv[1][i];
        while (argv[1][i] && argv[1][i] != ' ' && !(argv[1][i] >= 9 && argv[1][i] <= 13))
            i++;
        end = &argv[1][i];
        while (argv[1][i] == ' ' || (argv[1][i] >= 9 && argv[1][i] <= 13))
            i++;
        while (argv[1][i])
        {
            while (argv[1][i] == ' ' || (argv[1][i] >= 9 && argv[1][i] <= 13))
                i++;
            while (argv[1][i] && argv[1][i] != ' ' && !(argv[1][i] >= 9 && argv[1][i] <= 13))
            {
                write(1, &argv[1][i], 1);
                i++;
            }
            while (argv[1][i] == ' ' || (argv[1][i] >= 9 && argv[1][i] <= 13))
                i++;
            if (argv[1][i] != '\0')
                write(1, " ", 1);
            first_word = 1;
        }
        if (first_word)
            write(1, " ", 1);
        write_word(start, end);
    }   
    write(1, "\n", 1);
    return 0;
}