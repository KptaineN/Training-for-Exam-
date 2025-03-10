/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/16 16:42:08 by nkiefer           #+#    #+#             */
/*   Updated: 2024/10/16 16:42:12 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

char    *ft_strdup(char *src)
{
        char    *newstr;
        int     size;
        int     i;

        size = 0;
        while (src[size])
                ++size;
        if(!(newstr = malloc(sizeof(char) * (size + 1))))
                return (NULL);
        i = 0;
        while (src[i])
        {       
                newstr[i] = src[i];
                i++;
        }       
        newstr[i] = '\0';
        return (newstr);
}   
