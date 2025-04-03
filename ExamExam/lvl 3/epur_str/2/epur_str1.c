/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   epur_str1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 13:09:40 by nkiefer           #+#    #+#             */
/*   Updated: 2025/02/19 13:14:53 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unsitd.h>

int	ft_ispace(int c)
{
	return (c == 32 || (c >= 9 && c <= 13))
}

void epur_str(char *str)
{
	int i = 0;
	while (is_space(str[i]))
		i++;
	while (str[i])
	{
		if (is_space(str[i]))
			space = 1;
		else
		{
			if (!space)
				write(1, " ", 1);
			space = 0;
			write(1, &str[i], 1);
		}
		i++;
	}
}


int	main(int argc, char **argv)
{
	if (argc == 2)
		epur_str(argv[1]);
	write(1, "\n", 1);
}
