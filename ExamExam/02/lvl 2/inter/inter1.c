/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inter1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/18 13:13:46 by nkiefer           #+#    #+#             */
/*   Updated: 2025/02/18 13:21:16 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	check_double(char *str, char c, int posi)
{
	int i = 0;
	while (i < posi)
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

void	inter(char *s1, char *s2)
{
	int i;
	int j;

	i = 0;
	while (s1[i])
	{
		j = 0;
		while (s2[j])
		{
			if (s1[i] == s2[j] && !check_double(s1, s1[i], i))
			{
				write(1, &s1[i], 1);
				break;
			}
			j++;
		}
		i++;
	}
}



int	main(int argc, char **argv)
{
	if (argc == 3)
		inter (argv[1], argv[2]);
	write(1, "\n", 1);
	return (0);
}
