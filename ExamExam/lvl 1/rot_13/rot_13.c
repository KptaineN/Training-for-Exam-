/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rot_13.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/13 13:23:07 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/13 14:23:41 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <unistd.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}	

char	rot13(char c)
{
	if (c >= 'a' && c <= 'z')
		return (((c - 'a' + 13)% 26) + 'a');
	else if (c >= 'A' && c <= 'Z')
		return (((c - 'A' + 13)% 26) + 'A');
	return (c);
}

int	main(int argc, char *argv[])
{
	int	i;

	if (argc != 2)
	{
		ft_putchar('\n');
		return (0);
	}
	i = 0;
	while (argv[1][i])
	{
		ft_putchar(rot13(argv[1][i]));
		i++;
	}
	ft_putchar('\n');
	return (0);
}	
