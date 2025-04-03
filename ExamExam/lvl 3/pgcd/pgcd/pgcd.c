#include <stdio.h>
#include <stdlib.h>

void	pgcd(char *s1, char *s2)
{
	int nb1 = atoi(s1);
	int nb2 = atoi(s2);

	if (nb1 > 0 || nb2 > 0)
	{
		while (nb2)
		{
			int temp = nb2;
			nb2 = nb1 % nb2;
			nb1 = temp;
		}
		printf("%d", nb1);
	}
}

int	main(int argc, char **argv)
{
	if (argc == 3)
		pgcd(argv[1], argv[2]);
	printf("\n");
	return (0);
}
