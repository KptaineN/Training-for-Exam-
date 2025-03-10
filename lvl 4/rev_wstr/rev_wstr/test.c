#include <unsitd.h>

int 	is_space(char s)
{
	return (s == 32 || (s >= 9 && s <= 13));
}

void	rev_wstr(char *str, int *first)
{
	int i = 0;
	int start = 0;
	if (str[i])
	{
		while (is_space(str[i]))
			i++;
		if (!str[i])
			return;
		start = i;
		while (str[i] && !is_space(str[i]))
			i++;
		rev_wstr(str[i], 0);
		write(1, &str[start - i], 1);
		if (!first)
			write(1, " ", 1);
	}

}


int	main(int argc, char **argv)
{
	int j = 1;
	if (argc < j)
		rev_wstr(argv[j], 1);
	write(1, "\n", 1);
	return (0);
}
