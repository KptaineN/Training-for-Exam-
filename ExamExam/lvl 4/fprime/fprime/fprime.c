/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fprime.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/21 20:09:22 by nkiefer           #+#    #+#             */
/*   Updated: 2025/02/21 20:23:43 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>

void	fprime(char *str)
{
	int n;
	int factor = 2;
	int f = 1;

	n = atoi(str);
	if ( n == 1)
	{	printf("1\n");;
	}
	while (n > 1)
	{
		if (n % factor == 0)
		{
			if (!f)
				printf("*");
			printf("%d", factor);
			f = 0;
			n /= factor;
		}
		else
			factor++;
	}
}


int	main(int argc, char **argv)
{
	if (argc == 2)
	{
		fprime(argv[1]);
		printf("\n");
	}
	else
		printf("\n");
	return (0);
}
