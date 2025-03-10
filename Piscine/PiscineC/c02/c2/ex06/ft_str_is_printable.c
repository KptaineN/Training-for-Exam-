/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_is_printable.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/16 15:06:41 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/16 18:53:13 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
/*
int	ft_str_is_printable(char *str);

int	main (void)
{
	char	str1[] = "o ye";
	char	str2[] = "öyè";
	char	str0[] = "";

	printf("c affichable:%d\n", ft_str_is_printable(str1));
	printf("c pas affichable:%d\n", ft_str_is_printable(str2));
	printf("R:%d\n", ft_str_is_printable(str0));
}*/
int	ft_str_is_printable(char *str)
{
	int	i;

	i = 0;
	while (str[i] == '\0')
	{
		return (1);
	}
	while (str[i] != '\0')
	{
		if (str[i] < 32 || str[i] > 126)
			return (0);
		i++;
	}
	return (1);
}
