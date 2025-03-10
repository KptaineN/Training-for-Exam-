#include <unistd.h>

void	print_one(char *str, char *seen)
{
	int i = 0;
	while (str[i])
	{
		if (seen[(unsigned char)str[i]] == 0)
		{
			write(1, &str[i], 1);
			seen[(unsigned char)str[i]] = 1;
		}
		i++;
	}
}

void	ft_union(char *s1, char *s2)
{
	char seen [256] = {0};
	print_one(s1, seen);
	print_one(s2, seen);
}


int	main(int argc, char **argv)
{
	if (argc == 3)
		ft_union(argv[1], argv[2]);
	write(1, "\n", 1);
	return (0);
}
