#include <unistd.h>

int	is_space(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
}

void	epur_str(char *str, int f)
{
	int i = 0;
	if (str[i])
	{
		while(is_space(str[i]))
			i++;
		if (!(str[i]))
			return ;
		int start = i;
		while (str[i] && !(is_space(str[i])))
			i++;
		if (!f)
                        write(1, " ", 1);
		write(1, &str[start], i - start); 	
		epur_str(&str[i], 0);
	}
}


int	main(int argc, char **argv)
{
	if (argc == 2)
		epur_str(argv[1], 1);
	write(1, "\n", 1);
	return (0);
}
