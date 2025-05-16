#include <stdlib.h>

int     nbrlen(int n)
{
        int i = 1;
        if (n < 0)
        {
                i++;
                n = -n;
        }
        if (n > 9)
        {
                n /= 10;
                i++;
        }
        return (i);
}

void    putnbr_stock(int n, char *str, int *i)
{
        if (n > 9)
        {
                putnbr_stock(n / 10, str, i);
                putnbr_stock(n % 10, str, i);
        }
        else
        {
                str[*i] = n + '0';
                (*i)++;
        }
}


char    *ft_itoa(int nbr)
{
        int len = nbrlen(nbr);
        int i = 0;
        char *str = malloc(sizeof(char) * (len + 1));

        if (nbr < 0)
        {
                str[i++] = '-';
                nbr = -nbr;
        }
        putnbr_stock(nbr, str, &i);
        str[i] = '\0';
        return (str);
} 
