/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solve_puzzle.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/15 16:06:40 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 16:13:10 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include "header.h"

bool solve_puzzle(int **grid, int row, int col, int *upcol, int *downcol, int *rowleft, int *rowright)
{
	if (row == SIZE)
	{
		return check_constraints(grid, upcol, downcol, rowleft, rowright); // Vérifier les contraintes une fois la grille remplie
    }

    if (col == SIZE)
    {
        return solve_puzzle(grid, row + 1, 0, upcol, downcol, rowleft, rowright); // Passer à la ligne suivante
    }

    if (grid[row][col] != 0)
    {
        return solve_puzzle(grid, row, col + 1, upcol, downcol, rowleft, rowright); // Passer à la cellule suivante
    }

    int value = 1;
    while (value <= SIZE)
    {
        if (is_valid(grid, row, col, value))
	{
            grid[row][col] = value;

            if (solve_puzzle(grid, row, col + 1, upcol, downcol, rowleft, rowright)) {
                return true; // Puzzle résolu avec cette valeur
            }

            grid[row][col] = 0; // Revenir en arrière
        }
        value++;
    }

    return false; // Pas de solution trouvée avec cette valeur
}
