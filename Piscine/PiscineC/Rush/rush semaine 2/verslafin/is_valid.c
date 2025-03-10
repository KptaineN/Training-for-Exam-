/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_valid.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/15 16:14:20 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 17:18:30 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#include <unistd.h>
#include "header.h"

int is_valid(int **grid, int row, int col, int num)
{
    int x = 0;
    while (x < SIZE)
    {
        if (grid[row][x] == num || grid[x][col] == num)
            return (0);
        x++;
    }
    return (1);
}

