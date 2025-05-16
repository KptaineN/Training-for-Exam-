unsigned int pgcd(unsigned int a, unsigned int b)
{
	unsigned int	temp;

	while (b != 0)
	{
		temp = b;
		b = a % b;
		a = temp;
	}
	return (a);
}


unsigned int    lcm(unsigned int a, unsigned int b)
{
	if ((int)a <= 0 ||(int)b <= 0)
		return(0);
	return ((int)a / pgcd((int)a, (int)b)) * (int)b;
}

