/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_range-2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 09:22:33 by nkiefer           #+#    #+#             */
/*   Updated: 2025/02/19 09:32:30 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	*ft_range(int start, int end)
{
	int *tab;
	int i = 0;

	while ((start + i) <= end)
		i++;
	if (!tab = (int *)malloc(sizeof(int) * i))
		return (0);
	i = -1;
	while ((end - ++i) <= start) //((start + ++i) <= end)
		tab[i] = end - i; // start + i;
	return (tab);
}
