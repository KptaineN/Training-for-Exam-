/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_visibility.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/15 16:46:57 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 17:03:29 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <unistd.h>
#include <stdlib.h>
#include"header.h"

int     check_visibility(int **grid, int *upcol, int *downcol, int *leftrow, int *rightrow)
{
        int i, j, visible, max;

        i = 0;
        while (i < SIZE)
        {
                visible = 1;
                max = grid[i][0];
                j = 1;
                while (j < SIZE)
                {
                        if (grid[i][j] > max)
                        {
                                max = grid[i][j];
                                visible++;
                        }
                        j++;
                }
		if (leftrow[i] && visible != leftrow[i])
                        return (0);
                visible = 1;
                max = grid[i][SIZE - 1];
                j = SIZE - 2;
                while (j >= 0)
                {
                        if (grid[i][j] > max)
                        {
                                max = grid[i][j];
                                visible++;
                        }
                        j--;
                }
                if (rightrow[i] && visible != rightrow[i])
                        return (0);
                i++;
        }
        j = 0;
        while (j < SIZE)
        {
                visible = 1;
                max = grid[0][j];
                i = 1;
                while (i < SIZE)
                {
                        if (grid[i][j] > max)
                        {
                                max = grid[i][j];
                                visible++;
                        }
                        i++;
                }
                if (upcol[j] && visible != upcol[j])
                        return (0);
                visible = 1;
                max = grid[SIZE -1][j];
                i = SIZE - 2;
                while (i >= 0)
                {
                        if (grid[i][j] > max)
                        {
                                max = grid[i][j];
                                visible++;
                        }
                        i--;
                }
                if (downcol[j] && visible != downcol[j])
                        return (0);
                j++;
        }
        return (1);
}
