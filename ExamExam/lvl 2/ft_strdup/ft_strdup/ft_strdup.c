/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 07:14:55 by nkiefer           #+#    #+#             */
/*   Updated: 2025/01/08 07:25:48 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.c>

char    *ft_strdup(char *src)
{
	int	i = 0;

	while (src[i])
		i++;
	char	*dest = malloc(sizeof(char) * i + 1);
	int	j = 0;
	while (src[j])	
	{
		dest[j] = src[j];
		j++
	}
	dest[j] == '\0';
	return (dest);
}	
