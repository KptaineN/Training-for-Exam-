#include <unistd.h>

int	mini_atoi(char *str)
{
	int i = 0;
	int res = 0;
	while (str[i] >= '0' && str[i] <= '9')
		res = (res * 10) + str[i++] - '0';
	return (res);
}

void	put_nbr(int n)
{
	if (n > 10)
		put_nbr(n / 10);
	char digit = n % 10 + '0';
	write(1, &digit, 1);
}

int	is_nbr(int c)
{
	return (c >= '0' && c <= '9');
}

void	nbrplus(char *str)
{
	int i = 0;
	int  n = 0;
	while (is_nbr(str[i]))
	{
		if (str[i + 1] == '\0')
      	 		str[i] += 1;
		write(1, &str[i], 1);
		i++;
	}
}

void	str_i(char *str)
{
	int i = 0;

		while ((str[i] >= 'a' && str[i] <= 'z') || (str[i] >= 'A' && str[i] <= 'Z'))
			write(1, &str[i++], 1);
		if (is_nbr(str[i]))
		{
			nbrplus(&str[i]);
		}
		else
		{
			write(1, "1", 1);
		}
}


int	main(int argc, char **argv)
{
	if (argc == 2)
		str_i(argv[1]);
	write(1, "\n", 1);
	return (0);
}
