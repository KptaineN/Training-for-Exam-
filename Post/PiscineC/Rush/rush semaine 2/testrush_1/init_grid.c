/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_grid.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/15 12:18:25 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 12:19:12 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <unistd.h>
#include <stdlib.h>
#include "header.h"

int     **init_grid(void)
{
        int     **grid;
        int     i;
        int     j;
        grid = (int **)malloc(SIZE * sizeof(int *));
        i = 0;
        while (i < SIZE)
        {
                grid[i] = (int *)malloc(SIZE * sizeof(int));
                j = 0;
                while (j < SIZE)
                {
                        grid[i][j] = 0;
                        j++;
                }
                i++;
        }
        return (grid);
}
