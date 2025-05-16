/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_prime_sum.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 16:09:50 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/17 17:30:29 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	ft_atoi(char *s)
{
	int res = 0;

	while(*s >= '0' && *s <= '9')
		res = res * 10 + (*s++ - '0');
	return (res);
}

void	ft_putnbr(int n)
{
	if (n >= 10)
		ft_putnbr(n / 10);
       char digit = n % 10 + '0';
	write(1, &digit, 1);
}	

int	ft_is_prime(int num)
{
	int	i = 2;

	if (num <= 1)
		return (0);
	while (i * i <= num)
	{
		if (num % i == 0)
			return (0);
		i++;
	}
	return (1);
}

int	main(int argc, char **argv)
{
	int	i = 2;
	int	nbr;
	int	som = 0;

	if (argc == 2)
	{	
		nbr = ft_atoi(argv[1]);
		if (nbr > 0)
		{
			while (i <= nbr)
			{
				if (ft_is_prime(i))
					som += i;
				i++;
			}
		ft_putnbr(som);
		write(1, "\n", 1);
		return (0);
		}
	}
	write(1, "0\n", 2);
	return (0);
}
