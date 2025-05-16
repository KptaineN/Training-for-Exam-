/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_is_numeric.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 21:06:17 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/16 18:42:28 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
/*
int	ft_str_is_numeric(char *str);

int	main(void)
{
	char *str0;
	char *str1;
	char *str2;
	
	str0 = "123456789";
	str1 = "1234cs89";
	str2 = "";

	printf("123456789: %d\n", ft_str_is_numeric(str0));
	printf("1234cs89: %d\n", ft_str_is_numeric(str1));
	printf("R: %d\n", ft_str_is_numeric(str2));

	return(0);
}*/
int	ft_str_is_numeric(char *str)
{
	int	i;

	i = 0;
	while (str[i] == 0)
	{
		return (1);
	}
	while (str[i] != '\0')
	{
		if (str[i] < 48 || str[i] > 57)
		{
			return (0);
		}
		i++;
	}
	return (1);
}
