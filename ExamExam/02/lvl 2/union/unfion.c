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

int	main(int argc, char **argv)
{
	char seen[256] = {0};

	if (argc == 3)
	{
		print_one(argv[1], seen);
		print_one(argv[2], seen);
	}
	write(1, "\n", 1);
	return (0);
}
		


