#include <unistd.h>

int	is_vowel(char c)
{
	return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
}

int     is_upvowel(char c)
{
        return (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U');
}


void	disemvowel(char *str)
{
	int i = 0;
	while (str[i])
	{
		if (!(is_vowel(str[i]) || is_upvowel(str[i])))
		{
			write(1, &str[i], 1);
		}
		i++;
	}
}

int main (int argc, char **argv)
{
	if (argc == 2)
		disemvowel(argv[1]);
	write(1, "\n", 1);
	return (0);
}
