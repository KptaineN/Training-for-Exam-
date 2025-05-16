int	is_space(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
}

int	count_word(char *str)
{
	int i = 0;
	int count = 0;
	if (!str[i])
		return (0);
	while (str[i])
	{
		while (str[i] && is_space(str[i]))
			i++;
		if (str[i] && !(is_space(str[i])))
		{
			count++;
			while(str[i] && !(s_space(str[i])))
				i++;
		}
	}
	return (count);
}
