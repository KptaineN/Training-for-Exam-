#include <unistd.h>

int	ft_strlen(char *str)
{
	int i = 0;
	while (str[i])
	{
		i++;
	}
	return (i);
}

int	is_space(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
}

void	last_word(char *str)
{
	int i = 0;
	i = ft_strlen(&str[i]);
	i--;
	while (str[i] && is_space(str[i]))
		i--;
	if (str[i] && !is_space(str[i]))
	{
		while (!(str[i - 1] == 32))
			i--;
		while (str[i] && !is_space(str[i]))
			write(1, &str[i++], 1);
	}
}
		




int	main(int argc, char **argv)
{
	if (argc == 2)
		last_word(argv[1]);
	write(1, "\n", 1);
	return (0);
}

