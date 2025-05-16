/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_capitalizer.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 11:31:13 by nkiefer           #+#    #+#             */
/*   Updated: 2025/02/12 13:18:28 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <unistd.h>


int	main(int argc, char **argv)
{
	int i = 1;
	
	if (argc < 2)
	{
		write(1, "\n", 1);
		return(0);
	}
	while (i < argc)
	{		
		int j = 0;
		while (argv[i][j])
		{
			if (argv[i][j] >= 'A' && argv[i][j] <= 'Z')
				argv[i][j] += 32;
			if (argv[i][j] >= 'a' && argv[i][j] <= 'z' && argv[i][j - 1] == 32)
				argv[i][j] -= 32;
			if (argv[1][0] >= 'a' && argv[1][0] <= 'z')
                                argv[1][0] -= 32;

			write(1, &argv[i][j], 1);
			j++;
		}
		write(1, "\n", 1);
		i++;
	}
	return (0);
}
