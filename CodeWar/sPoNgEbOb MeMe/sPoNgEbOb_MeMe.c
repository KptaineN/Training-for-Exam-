#include <unistd.h>

int	is_lower(char c)
{
        return (c >= 'a' && c <= 'z');
}

int	is_upper(char c)
{
	return (c >= 'A' && c <= 'Z');
}

int	is_alpha(char c)
{
	return (is_lower(c) || is_upper(c));
}


char	bob(char c)
{
	if (is_lower(c))
		return (c - 32);
	if (is_upper(c))
		return (c + 32);
	return c;
}

void	eponge(char *str)
{
	int i = 0;
	int f = 1;

	while (str[i])
	{
		if (is_alpha(str[i]) && f)
			{
				char c = bob(str[i]);
				write(1, &c, 1);
				f = 0;
			}
		else
			{
				write(1, &str[i], 1);
				f = 1;
			}

	i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		eponge(argv[1]);
	write(1, "\n", 1);
	return (0);
}
