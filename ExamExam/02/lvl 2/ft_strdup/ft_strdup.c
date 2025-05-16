/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/30 15:59:04 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/30 16:08:16 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <stdlib.h>

int	ft_strlen(char *s)
{
	int	i = 0;
	while (s[i])
		i++;
	return(i);
}

char    *ft_strdup(char *src)
{
	int	len = ft_strlen(src);
	int	i = 0;
	char	*dst = malloc(sizeof(char) * len + 1); 

	while (src[i])
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] == "\0";
	return (dst);
}

