/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi_base.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/30 12:30:29 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/30 13:18:00 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


int	ft_atoi_base(const char *str, int str_base)
{
	int	res = 0;
	int	sign = 1;
	int	c;

	if (*str == '-')
	{
		sign = -1;
		str++;
	}
	while (*str)
	{
		if (*str >= '0' && *str <= '9')
			c = *str - '0';
		else if (*str >= 'A' && *str <= 'F')
			c = *str - 'A' + 10;
		else if (*str >= 'a' && *str <= 'f')
			c = *str - 'a' + 10;
		else
			break;
		if (c >= str_base)
			break;
		res = res * str_base + c;
		str++;
	}
	return (res * sign);
}

