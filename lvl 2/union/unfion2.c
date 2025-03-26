#include <unistd.h>

int       check(char *str, char c, int posi)
{
    int i = 0;
    while (i < posi)
    {
          if (str[i] == c)
                return (1);
          i++;
    }
    return (0);
  }
  
int is_in_str(char *str, char c)
{
	int i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}


void	print_union(char *s1, char *s2)
{
	int i = 0;
	int j = 0;
	while (s1[i])
	{
		if (!check(s1, s1[i], i))
			write(1, &s1[i], 1);
		i++;
	}
	while (s2[j])
	{
	        if (!is_in_str(s1, s2[j]) && !check(s2, s2[j], j))
	              write(1, &s2[j], 1);
		j++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 3)
		print_union(argv[1], argv[2]);
	write(1, "\n", 1);
	return (0);
}
		


