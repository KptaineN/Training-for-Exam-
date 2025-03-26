#include <stdlib.h>

int get_len(int n)
{
    int len = 0;
    if (n <= 0)
        len++;
    while (n != 0)
    {
        n /= 10;
        len++;
    }
    return (len);
}

char *ft_itoa(int nbr)
{
    int num;
    int len = get_len(nbr);
    char *arr = malloc(sizeof(char) * (len + 1));
    if (!arr)
        return (NULL);
    
    arr[len] = '\0';
    len--;

    if (nbr < 0)
    {
        arr[0] = '-';
        num = -nbr;
    }
    else
        num = nbr;

    if (num == 0)
        arr[len] = '0';

    while (num != 0)
    {
        arr[len] = (num % 10) + '0';
        num /= 10;
        len--;
    }
    return (arr);
}

