/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enforce_rules.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/15 12:24:43 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 12:44:01 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <stdio.h>
#include <unistd.h>
#include "header.h"

void    enforce_rules(int **grid, int *upcol, int *downcol, int *rowleft, int *rowright)
{
        int i, j;
 i = 0;
        while (i < SIZE)
        {
                if (rowleft[i] == 1)
                        grid[i][0] = SIZE;
                if (rowright[i] == 1)
                        grid[i][SIZE - 1] = SIZE;
                i++;
        }
        j = 0;
        while (j < SIZE)
        {
                if (upcol[j] == 1)
                        grid[0][j] = SIZE;
                if (downcol[j] == 1)
                        grid[SIZE - 1][j] = SIZE;
                j++;
        }
        i = 0;
        while (i < SIZE)
        {
                j = 0;
                while (j < SIZE)
                {
                        if (grid[i][j] == 0)
                        {
                                int value = 1;
                                int is_valid = 0;
                                while (!is_valid && value <= SIZE)
                                {
                                        int k;
                                        is_valid = 1;
                                        k = 0;
                                        while (k < SIZE)
                                        {
                                                if (grid[i][k] == value || grid[k][j] == value)
                                                {
                                                        is_valid = 0;
                                                        break;
                                                }
                                                k++;
                                        }
                                        if (is_valid)
                                                grid[i][j] = value;
                                        value++;
                                }
                        }
                        j++;
                }
                i++;
        }
}

