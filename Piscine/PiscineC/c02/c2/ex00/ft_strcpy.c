/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 18:28:02 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/16 11:09:58 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
/*
#include <stdio.h>

char	*ft_strcpy(char *destination, char *source);

int main(void)
{
        char source[] = "a l'aide";
        char destination[9];

        ft_strcpy(destination, source);
        printf("%s\n", destination);

        return (0);
}
*/
char	*ft_strcpy(char *destination, char *source)
{
	int	i;

	i = 0;
	while (source[i] != '\0')
	{
		destination[i] = source[i];
		i++;
	}
	destination[i] = '\0';
	return (destination);
}
