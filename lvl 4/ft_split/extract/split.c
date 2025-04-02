char	**ft_split(char *str)
{
	char **arr = malloc(sizeof(char *) * (count_word(str) + 1));
	int i = 0;
	int len = 0;
	
	while (str[i])
	{
		while (str[i] && is_space(str[i]))
			i++;
		if (str[i] && !(is_sapce(str[i])))
		{
			arr[len] = malloc_word(&str[i]);
			len++;
			while (str[i] && !(is_sapce(str[i])))
				i++;
		}
	}
	arr[len] = '\0';
	return (arr);
}

