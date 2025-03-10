#include <unistd.h>

void	put_str(char *str)
{
	int  i = 0;
	while(str[i])
		write(1, &str[i++], 1);
}

void	wdmatch(char *s1, char *s2)
{
	int i = 0;
	int j = 0;

	while(s2[j])
	{
		if (s2[j++] == s1[i])
			i++;
	}
	if (!(s1[i]))
		put_str(s1);
}

int	main(int argc, char **argv)
{
	if (argc == 3)
		wdmatch(argv[1], argv[2]);
	write(1, "\n", 1);
	return(0);
}
