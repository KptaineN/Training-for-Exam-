/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rostring.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/30 13:57:18 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/30 15:14:48 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	write_word(char *start,char *end)
{
	while (start < end)
	{
		write(1, start, 1);
			start++;
	}
}
			

int	main(int argc, char **argv)
{
	char	*c;
	char	*i_start_wrd;
	char	*i_end_wrd;
	int	word_printed = 0;

	if (argc > 1)
	{
		c = argv[1];
			while (*c == 32 || (*c >= 9 && *c <= 13))
				c++;
			i_start_wrd = c;
			while (*c && *c != 32 && !(*c >= 9 && *c <= 13))
				c++;
			i_end_wrd = c;
			while (*c == 32 || (*c >= 9 && *c <= 13))
				c++;
			while (*c)
			{
				while (*c == 32 || (*c >= 9 && *c <= 13))
					c++;	
				while (*c && *c != 32 && !(*c >= 9 && *c <= 13))
				{
				 		write(1, c, 1);
						c++;
				}
				while (*c == 32 || (*c >= 9 && *c <= 13))
                                        c++;
				if (*c)
					write(1, " ", 1);
				word_printed = 1;
			}
			if (word_printed)
				write(1, " ", 1);
			write_word(i_start_wrd, i_end_wrd);
	}
	write(1, "\n", 1);
	return (0);
}


			





