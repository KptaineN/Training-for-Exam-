#include <unistd.h>

int	is_space(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
}


int	print_word(char *str, int start, int end)
{
	write(1, str + start, end - start);
}

void	rostring(char *str, int f)
{
	char	*first_word = NULL;
	int 	first_len = 0;

	int i = 0;
	int start;
	int end;

	while (is_space(str[i]))
		i++;
	if (!(str[i]))
	{
		if (first_word)
		{
			write(1, " ", 1);
			write(1, first_word, first_len);
		}
		return ;
	}
	start = i;
	while (str[i] && !(is_space(str[i])))
		i++;
	end = i;
	if (!first_word)
	{
		first_word = str + start;
		first_len = end - start;
	}
	else
	{
		if (!first)
			write(1, " ", 1);
		print_word(str, start, end);
	}
	rostring(str + end, 0);
}

int	main(int argc, char **argv)
{
	if (argc > 1)
		rostring(argv[1], 1);
	write(1, "\n", 1);
	return (0);
}





int	main(int argc, char **argv)
{
	if (argc < 1)
		rostring(argv[1], 1);
	write(1, "\n", 1);
	return (0);
}

