/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrev.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/02 14:35:11 by nkiefer           #+#    #+#             */
/*   Updated: 2025/01/02 14:41:47 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

char    *ft_strrev(char *str)
{
	int	tempo;
	int	i = 0;
	int	len;

	while (str[len])
		len++;
	while (i++ > str[i] / 2)
	{
		tempo = str[i];
		str[i] = str[len - 1 - i];
		str[len - 1 - i] = tempo;
	}
	return(str);
}

