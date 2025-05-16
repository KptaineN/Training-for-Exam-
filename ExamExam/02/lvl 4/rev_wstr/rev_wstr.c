/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_wstr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 18:00:57 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/19 18:27:56 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include<unistd.h>
#include<stdlib.h>

int	main(int argc, char **argv)
{
	int i = 0;
	int	start;
	int	end;

	if (argc == 2)
	{
		while (argv[1][i])
			i++;
		while (i >= 0)
		{
			while (argv[1][i] == 32 || argv[1][i] == '\t' || argv[1][i] == '\0')
				i--;
			end = i;
			while (argv[1][i] && argv[1][i] != 32 && argv[1][i] != 9)
				i--;
			start = i + 1;
			int flag = start;
			while (start <= end)
			{
				write(1, &argv[1][start], 1);
				start++;
			}
			if (flag != 0)
				write(1, " ", 1);
		}	
	}
	write(1, "\n", 1);
}
