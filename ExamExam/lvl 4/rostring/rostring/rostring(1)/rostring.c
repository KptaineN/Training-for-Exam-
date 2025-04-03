#include <unistd.h>

int	is_space(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
}

void	rostring(char *str)
{
	int i = 0;
	int j = 0;
	int word = 0;

	while (str[i])
	{
		while (is_space(str[i]))
			i++;
        	if (str[i] && !is_space(str[i]))
		{
			if (j == 0)
			{
				while (str[i] && !is_space(str[i]))
				{
					j++;
					i++;
				}
			}
			else
			{
				if (word)
					write(1, " ", 1);
				while (str[i] && !is_space(str[i]))
				{
					write(1, &str[i], 1);
					i++;
				}
				word = 1;
			}
     		}
	}
	i = 0;
	while (is_space(str[i]))
               	i++;
	if (word && j > 0)
		write(1, " ", 1);
	while (j--)
	{
		write(1, &str[i], 1);
		i++;	
	}
}


int 	main(int argc, char **argv)
{
	if (argc >= 2)
		rostring(argv[1]);
	write(1, "\n", 1);
	return (0);
}
