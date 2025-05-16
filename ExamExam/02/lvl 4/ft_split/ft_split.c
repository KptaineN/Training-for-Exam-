/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 23:25:28 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/19 23:50:35 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>

char	*ft_strncpy(char *s1, char *s2, int n)
{
	int	i = -1;
	while (++i < n && s2[i])
		s1[i] = s2[i];
	s1[i] = '\0';
	return (s1);
}

char	**ft_split(char *str)
{
	int	i = 0, wc = 0, k = 0, j;
	char	**out;

	while(str[i])
	{
		while(str[i] && (str[i] == 32 || str[i] >= 9 && str[i] <= 13))
			i++;
		if (str[i])
			wc++;
		while (str[i] && (str[i] != 32 || (!(str[i] >= 9 && str[i] <= 13))))
			i++;
	}
	out = (char **)malloc(sizeof(char *) * (wc + 1));
	if (!out)
		return (NULL);
	i = 0;
	while (str[i])
	{
		while ((str[i] && (str[i] == 32 || str[i] >= 9 && str[i] <= 13)))					
			i++;
		j = i;
		while (str[i] && (str[i] != 32 || (!(str[i] >= 9 && str[i] <= 13))))
			i++;
		if (i > j)
		{
			out[k] = (char *)malloc(sizeof(char) * (i - j) + 1);
			if (!out[k])
				return (NULL);
			ft_strncpy(out[k++], &str[j], i - j);
		}
	}
	out[k] = NULL;
        return (out);
}



