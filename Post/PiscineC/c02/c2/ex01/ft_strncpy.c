/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 16:33:09 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/16 11:32:04 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

char	*ft_strncpy(char *destination, char *source, unsigned int n)
{
	unsigned int	i;

	i = 0;
	while (source[i] != '\0' && i < n)
	{
		destination[i] = source[i];
		i++;
	}
	while (i < n)
	{
		destination[i] = '\0';
		i++;
	}
	return (destination);
}
/*int     main(void)
{
        char    destination [19];
        char    *source = "Bonjour, il y a 17";
        ft_strncpy(destination, source, 18);
        printf("destination : %s\n", destination);
        return(0);
}*/
