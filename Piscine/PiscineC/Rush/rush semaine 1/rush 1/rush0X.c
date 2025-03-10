/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rush0X.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/08 18:51:33 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/08 20:15:09 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

char ft_putchar(char c);

void rush(int a, int	b)
{
	int	hrz; hrz = 0;
       	while (hrz < b)
	{
		int	cln; cln = 0;
		while (cln < a)
		{
			if ((cln == 0 && hrz == 0) || (cln == 0 && hrz == b-1))
				ft_putchar ('A');
				cln++;
			else if	((cln >= a-1 && hrz >= b-1) || (hrz == 0 && cln == a-1))
				ft_putchar('C');
				cln++;
			else if ((cln > 0 && hrz == )0 || (cln > 0 && hrz == b-1))
				ft_putchar('B');
				cln++;
			else if ((cln == 0 && hrz > )0 || (cln == a-1 && hrz < b-1))
				ft_putchar('B');
				cln++;
			else
				ft_putchar(' ');
				cln++}
		ft_putchar('\n');
		hrz++;
	}
}

