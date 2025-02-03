/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hidenp.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 17:51:45 by nkiefer           #+#    #+#             */
/*   Updated: 2025/01/10 18:13:15 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	main(int argc, char **argv)
{
	int i = 0;
	int j = 0;
	if (argc != 3)
	{
		write(1, "\n", 1);
		return (0);
	}
	while (argv[2][j])
	{
		if (argv[2][j] && argv[1][i])
			i++;
		j++;
		if (!argv[1][i])
			break;
	}
	if (!argv[1][i])
		write(1, "0", 1);
	else
		write(1, "1", 1);
	write(1, "\n", 1);
	return (0);
}	
