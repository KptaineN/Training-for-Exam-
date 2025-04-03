/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rrange.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/20 18:22:22 by nkiefer           #+#    #+#             */
/*   Updated: 2024/11/20 18:32:04 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

int	*ft_rrange(int start, int end)
{
	int	*arr;
	int	size;
	int	i;

	if (start >= end)
		return (0);
	size = end - start + 1;
	arr = (int *)malloc(sizeof(int) * size);
	if (arr == NULL)
		return (NULL);
	i = 0;
	while (i < size)
	{
		arr[i] = end - i;
		i++;
	}
	return (arr);
}

int     *ft_rrange(int start, int end)
{
    int i;
    int *range;
    int size;

    if (start < end)
        size = end - start + 1;
    else
        size = start - end + 1;
    range = (int *)malloc(sizeof(int) * size);
    if (!range)
        return (NULL);
    i = 0;
    if (start < end )
        {
            while (i < size)
            {
            range[i] = end;
                end--;
            i++;
            }
    }
    return (range);
}
