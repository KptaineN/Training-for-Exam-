/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/1i5 11:26:01 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 15:17:51 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "header.h"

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
        enforce_rules(grid, upcol, downcol, rowleft, rowright);
	// Application des règles sur la grille
        print_final_grid(grid);// Affichage de la grille finale
        grid_free(grid);
}
