/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_is_alpha.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 20:08:54 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/17 17:15:45 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
/*
int	ft_str_is_alpha(char *str);

int main	(void)
{
	char *str0 = "QueLalphabet";
	char *str1 = "@utr3 ch@R";
	char *str2 = "";
	 
	printf("QueLalphabet: %d\n", ft_str_is_alpha(str0));
	printf("@utr3 ch@R: %d\n", ft_str_is_alpha(str1));
	printf("R: %d\n", ft_str_is_alpha(str2));
	
	return(0);
}
*/
int	ft_str_is_alpha(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '\0')
	{
		return (1);
	}
	while (str[i] != '\0')
	{
		if ((str[i] < 97 || str[i] > 122) && (str[i] < 65 || str[i] > 90))
		{
			return (0);
		}
		i++;
	}
	return (1);
}
