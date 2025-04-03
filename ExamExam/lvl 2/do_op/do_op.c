/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_op.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 09:45:06 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/19 10:17:54 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include<stdio.h>
#include<stdlib.h>

int	main(int argc, char *argv[])
{
	if (argc == 4)
	{
		if (argv[2][0] == '+')
			printf("%d", (atoi(argv[1])) + (atoi(argv[3])));
		if (argv[2][0] == '-')
			printf("%d", (atoi(argv[1])) - (atoi(argv[3])));
		if (argv[2][0] == '*')
			printf("%d", (atoi(argv[1])) * (atoi(argv[3])));
		if (argv[2][0] == '/')
			printf("%d", (atoi(argv[1])) / (atoi(argv[3])));
		if (argv[2][0] == '%')
			printf("%d", (atoi(argv[1])) % (atoi(argv[3])));
	}
	printf("\n");
	return(0);
}


		
