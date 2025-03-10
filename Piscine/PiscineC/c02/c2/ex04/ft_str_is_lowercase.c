/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_is_lowercase.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 21:58:09 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/17 19:40:52 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
/*
int	ft_str_is_lowercase(char *str);

int	main(void)
{
	char	*str1= "Gmal-0-Q"; 
	char	*str2 = "gmaloq";
	char	*str0 = "";

	printf("avec MAJUSCULE: %d\n", ft_str_is_lowercase(str1));
	printf("sans majuscule: %d\n", ft_str_is_lowercase(str2));
	printf("r: %d\n", ft_str_is_lowercase(str0));
	return(0);
}*/
int	ft_str_is_lowercase(char *str)
{
	int	i;

	i = 0;
	if (str[0] == '\0')
	{
		return (1);
	}
	while (str[i] != '\0')
	{
		if (str[i] < 97 || str[i] > 122)
			return (0);
		i++;
	}
	return (1);
}
