/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_str.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/18 13:31:31 by nkiefer           #+#    #+#             */
/*   Updated: 2025/02/18 14:25:35 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int 	is_space(char s)
{
	return (s == 32 || (s >= 9 && s <= 13));
}

void	expand_str(char *str)
{
	int i = 0;
	int flag = 0;

	while (is_space(str[i]))
		i++;
	while (str[i])
	{
		if (is_space(str[i]))
			flag = 1;
		else
		{
			if (flag)
				write(1, "   ", 3);
			flag = 0;
			write(1, &str[i], 1);
		}
		i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		expand_str(argv[1]);
	write(1, "\n", 1);
	return (0);
}

