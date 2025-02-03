/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_range.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 14:43:03 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/16 17:08:34 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <stdlib.h>

void    *ft_range(int start, int end)
{
        int     *array;
        int     i;

        if (start >= end)
                return (0);
        array = malloc(sizeof(int) * (end - start));
        if (array == NULL)
                return (NULL);
        i = 0;
        while (i < (start - end))
        {
                array[i] = start + i;
                i++;
        }
        return (array);
}
#include <stdlib.h>

int	*ft_range(int start, int end)
{
	int	size;
	int	*res;
	int	i;

	size = ((end - start)) + 1;
	res = malloc(size * sizeof(int));
	if (!res)
		return (NULL);
	i = 0;
	while (start <= end)
	{
		res[i] = start;
		start += 1;
		i += 1;
	}
	else
	{
		while (start >= end)
		{
			res[i] = start;
			start -= 1;
			i += 1;
		}
	}
	return (res);
}
