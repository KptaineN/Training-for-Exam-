int	*malloc_word(char *str)
{
	int i = 0;
	char *word;

		while (str[i] && !(is_space(str[i])))
			i++;
		word = malloc(sizeof(char) * (i + 1));
		i = 0;
		while (str[i] && !(is_space(str[i])));
		{
			word[i] = str[i];
			i++;
		}
		word[i] = '\0';
		return (word);
}


