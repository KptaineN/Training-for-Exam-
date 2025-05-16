/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_final_grid.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/15 12:16:01 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 14:16:35 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <unistd.h>
#include <stdlib.h>
#include "header.h"

void    print_final_grid(int **grid)
{
        int             i;
        int             j;
        char    num;
        i = 0;
        while (i < SIZE)
        {
                j = 0;
                while (j < SIZE)
                {
                        num = grid[i][j] + '0';
                        write(1, &num, 1);
                        if (j < (SIZE - 1))
				write(1, " ", 1);
                        j++;
                }
                write(1, "\n", 1);
                i++;
        }
}
