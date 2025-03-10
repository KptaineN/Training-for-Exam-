/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_iterative_factorial.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 13:27:45 by nkiefer           #+#    #+#             */
/*   Updated: 2024/10/18 16:22:23 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_iterative_factorial(int nb)
{
	int	resu;

	resu = 1;
	if (nb >= 0 && nb <= 12)
	{
		while (nb > 0)
		{
			resu *= nb;
			nb -= 1;
		}
		return (resu);
	}
	else
		return (0);
}
