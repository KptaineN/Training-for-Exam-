/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solve.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/15 16:49:49 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 17:07:01 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <unistd.h>
#include <stdlib.h>
#include "header.h"

int     solve(int **grid, int *upcol, int *downcol, int *leftrow, int *rightrow, int row, int col)
{
        int     num;

        if (row == SIZE)
                return (check_visibility(grid, upcol, downcol, leftrow, rightrow));
        if (col == SIZE)
                return (solve(grid, upcol, downcol, leftrow, rightrow, row + 1, 0));
        if (grid[row][col] != 0)
                return (solve(grid, upcol, downcol, leftrow, rightrow, row, col + 1));
        num = 1;
        while (num <= SIZE)
        {
                if (is_valid(grid, row, col, num))
                {
                        grid[row][col] = num;
                        if (solve(grid, upcol, downcol, leftrow, rightrow, row, col + 1))
                                return (1);
                        grid[row][col] = 0;
                }
                num++;
        }
        return (0);
}

