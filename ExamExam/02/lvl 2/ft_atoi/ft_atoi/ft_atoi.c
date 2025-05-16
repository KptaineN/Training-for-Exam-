int	ft_atoi(const char *str)
{
	int i = 0;
	int resu = 0;
	int sign = 1;

	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		resu = (resu * 10) + (str[i] - '0');
		i++;
	}
	return (resu * sign);
}
		
