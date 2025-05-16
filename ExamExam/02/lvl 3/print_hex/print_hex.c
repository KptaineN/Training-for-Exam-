/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_hex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/03 22:36:08 by nkiefer           #+#    #+#             */
/*   Updated: 2025/01/03 22:47:28 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	f_atoi(char *s)
{
	int res = 0;
	while (*s)
		res = res * 10 + *s++ - '0';
	return (res);
}

void	print_hex(int n)
{
	char hex[16] = "0123456789abcdef";

	if (n >= 16)
		print_hex(n / 16);
	write(1, &hex[n % 16], 1);
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		print_hex(f_atoi(argv[1]));				
	write(1, "\n", 1);
	return (0);
}
