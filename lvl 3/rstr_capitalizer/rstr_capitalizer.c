/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rstr_capitalizer.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 18:49:34 by nkiefer           #+#    #+#             */
/*   Updated: 2025/01/09 19:29:17 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	main (int argc, char **argv)
{
	int i = 0;
	int j = 1;

	while (j < argc)
	{
		int i = 0;
		while (argv[j][i])
		{
			if (argv[j][i] >= 'A' && argv[j][i] <= 'Z')
				argv[j][i] += 32;
			if (argv[j][i] && argv[j][i] >= 'a' && argv[j][i] <= 'z' && argv[j][i + 1] == 32 || (argv[j][i + 1] >= 9 && argv[j][i + 1] <= 13))
			{
				argv[j][i] -= 32;
			}
			else if (argv[j][i + 1] == '\0')
			{
					argv[j][i] -= 32;
			}
			write(1, &argv[j][i], 1);
			i++;
		}
		write(1, "\n", 1);
		j++;	
	}
	return (0);
}
