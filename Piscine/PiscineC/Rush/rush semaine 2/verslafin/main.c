/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/1i5 11:26:01 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 17:31:30 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "header.h"

int solve(int **grid, int *upcol, int *downcol, int *leftrow, int *rightrow, int x, int y);

int     main(void)
{
        int input[SIZE * SIZE] = {0};
        int upcol[SIZE], downcol[SIZE], rowleft[SIZE], rowright[SIZE];
        int **grid;
        int i;
        i = 0;
        while (i < SIZE)
        {
                upcol[i] = input[i];
                downcol[i] = input[i + SIZE / 4];
                rowleft[i] = input[i + SIZE / 4];
                rowright[i] = input[i + SIZE /4 ];
                i++;
        }
        grid = init_grid();// Initialisation de la grille
        
	// Application des règles sur la grille
          if (solve(grid, upcol, downcol, rowleft, rowright, 0, 0))
                print_grid(grid);
        else
                write(1, "Error\n", 6);

        grid_free(grid);
}
