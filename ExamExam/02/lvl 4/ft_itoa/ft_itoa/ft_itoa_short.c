#include <stdlib.h>

int	ft_getlen(int nbr)
{
	int len = 0;
	if (nbr <= 0)
		len++;
	while (nbr != 0)
	{
		nbr /= 10;
		len++;
	}
	return (len);
}

char	*ft_itoa(int nbr)
{
	char *arr;
	int i = 0;
	int len = 0;
	unsigned int num = 0;

	len = ft_getlen(nbr);
	arr = malloc(sizeof(char) * len + 1);
	arr[len] = '\0';
	if (nbr < 0)
	{
		arr[i] = '-';
		i++;
		num = -nbr;
	}
	else
		num = nbr;
	while (len > i)
	{
		arr[--len] = (num % 10) + '0';
		num /= 10;
	}
	return (arr);
}
