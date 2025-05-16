#include <stdlib.h>
//#include <boolstd.h>

int 	nbrlen (long int n)
{
	int i = 0;
	if(n < 0)
	{
		n *= -1;
		i++;
	}
	while (n != 0)
	{
		n /= 10;
		i++;
	}
	return (i);
}

void	putnbr_stock(long int n, char *str, int *i)
{
	if (n > 9)
	{
		putnbr_stock(n / 10, str, i);
		str[(*i)++] = n % 10 + '0';	
		//	putnbr_stock(n % 10, str, i);
	}
	else
	{
		str[(*i)++] = n + '0';
	}
}
		       
char	*ft_itoa(int nbr)
{

	char *res;
	int i = 0;
	long int longnbr = nbr; 

	res = malloc ((nbrlen(longnbr) + 1)*sizeof(char));
	if (!res)
		return NULL;
	if (longnbr < 0)
	{
		res[i] = '-';
		longnbr = -longnbr;
		i++;
	}
	putnbr_stock(longnbr, res, &i);
	res[i] = '\0';
	return (res);
}



/*
#include <stdio.h>

int main(int argc, char **argv)
{
	char *n = ft_itoa(atoi(argv[1]));
	printf("%s", n);
	free(n);
	return (0);
}*/
