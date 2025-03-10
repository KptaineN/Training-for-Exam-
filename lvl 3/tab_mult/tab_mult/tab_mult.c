#include <unistd.h>


int	ft_atoi(char *str)
{
	int i = 0;
	int res = 0;

	while (str[i] >= '0' && str[i] <= '9')
		res = (res * 10 ) + (str[i++] - '0');
	return (res);
}

void	ft_putnbr(int c)
{
	char digit;

	if (c >= 10)
		ft_putnbr(c / 10);
	digit = c % 10 + '0';
	write(1, &digit, 1);
}

void	ft_putstr(char *str)
{
	int i = 0;
	while (str[i])
		i++;
	write(1, str, i);
}

void	tab_mult(char *str)
{
	int resu;
	int n;
	int i;

	n = ft_atoi(str);
	i = 1;
	while (i <= 9)
	{
		resu = i * n;
		ft_putnbr(i);
		ft_putstr(" x ");
		ft_putnbr(n);
		ft_putstr(" = ");
		ft_putnbr(resu);
		ft_putstr("\n");
		i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		tab_mult(argv[1]);
	else
		write(1, "\n", 1);
	return (0);
}
