#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"

int is_not_nbr(char n)
{
    return (n < 48 || n > 57);
}

int is_nbr(int n)
{
    return (n >= 48 && n <= 57);
}

void put_str(char *c)
{
    int i = 0;
    while (c[i] != '\0')
    {
        write(1, &c[i], 1);
        i++;
    }
}


int main(int argc, char **argv)
{
    if (argc != 3)
        return (printf("error number of argv invalid"), 1);
    
    int i = 0;
    int n = 0;  
    
    if (argv[1][0] == '-')
    {
        return (printf("error not a valide positive number\n"), 1);
    } 

    if (!is_nbr(argv[1][i]))
    {
        return (printf("error not a number\n"), 1);
    }
    n = atoi(argv[1]);

    while (n)
    {
            n--;
            put_str(argv[2]);
           // write(1, " ", 1);
    }
    write(1, "\n", 1);
    return 0;
}


