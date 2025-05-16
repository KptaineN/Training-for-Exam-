/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   epur_str.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 11:03:07 by nkiefer           #+#    #+#             */
/*   Updated: 2025/01/05 11:52:33 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>


int	ft_ispace(int c)
{
	if (c == 32 || (c >= 9 && c <= 13))
		return (1);
	return (0);
}


int	main(int argc, char **argv)
{
	int	i =0;
	if (argc != 2)
	{
		write(1, "\n", 1);
		return (0);
	}
	while (argv[1][i])
	{	
		if (i != 0)
			write(1, " ", 1);
		while (argv[1][i] && ft_ispace(argv[1][i]))
			i++;
		while ( argv[1][i] && !ft_ispace(argv[1][i]))
		{
			write(1, &argv[1][i], 1);
			i++;
		}
		while (argv[1][i] && ft_ispace(argv[1][i]))
			i++;
	}	
	write(1, "\n", 1);
	return (0);
}
