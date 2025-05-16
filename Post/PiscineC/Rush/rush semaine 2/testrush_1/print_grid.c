/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_grid.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/15 16:42:11 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 16:44:11 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include "header.h"

void    ft_putchar(char c)
{
        write(1, &c, 1);
}

void    print_grid(int **grid)
{
        int             i;
        int             j;

        i = 0;
        while (i < 4)
        {
                j = 0;
                while (j < 4)
                {
                        ft_putchar(grid[i][j] + '0');
                        if (j < 3)
                                ft_putchar(' ');
                        j++;
                }
                ft_putchar('\n');
                i++;
        }
}

