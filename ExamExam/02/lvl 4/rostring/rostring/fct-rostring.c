#include <unistd.h>


int	is_space(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
}

void	rostring(char *str)
{
	int i = 0;
	int j = 0;
	int start = 0;
	int fword = 0;
	int f = 0;
	while (str[i] && is_space(str[i]))
		i++;
	start = i;
	while (str[i] && !is_space(str[i]))
	{
		fword++;
		i++;
	}
	while (str[i])
	{
		while (str[i] && is_space(str[i]))
                	i++;
		if (str[i])
		{
			if (f)
				write(1, " ", 1);
			f = 1;
			while (str[i] && !is_space(str[i]))
			{
				write(1, &str[i], 1);
				i++;
			}
		}
	}
	if (fword > 0)
	{
		if (f)
			write(1, " ", 1);
		j = 0;
		while (j < fword)
		{
			write(1, &str[start + j], 1);
			j++;
		}
	}
}

			

int	main(int argc, char **argv)
{
	if (argc == 2)
		rostring(argv[1]);
	write(1, "\n", 1);
	return (0);
}
