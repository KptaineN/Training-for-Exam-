/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tab_mult.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/22 10:31:18 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/22 11:45:01 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	ft_atoi(char *ptr)
{
	int	res = 0;
	while(*ptr)
		res = (res * 10) + (*ptr++ - '0');
	return (res);
}

void	put_nbr(int nb)
{
	if (nb >= 10)
		put_nbr(nb / 10);
	char digit = nb % 10 + '0';
	write(1, &digit, 1);
}

int	main(int argc, char *argv[])
{
	int	i = 1;

	if (argc == 2)
	{
		 int nbr = ft_atoi(argv[1]);
			while (i <= 9 && nbr <= 2147483647)
			{
				put_nbr(i);
				write(1, " x ", 3);
				put_nbr(nbr);
				write(1, " = ", 3);
				put_nbr(i * nbr);
				write(1, "\n", 1);
				i++;
			}
	}
	else
		write(1, "\n", 1);
	return (0);
}
				

