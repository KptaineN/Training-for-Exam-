/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_contrainte.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/15 15:48:54 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 15:50:50 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <stdbool.h>
#include <unistd.h>
#include "header.h"

bool check_constraints(int **grid, int *upcol, int *downcol, int *rowleft, int *rowright)
{
	int i, j;
	int max_visible;
	int visible;

    // Vérifier les lignes
    i = 0;
    while (i < SIZE) {
        // Vérifier visibilité de gauche
        if (rowleft[i] != 0) {
            max_visible = 0;
            visible = 0;
            j = 0;
            while (j < SIZE) {
                if (grid[i][j] > max_visible) {
                    max_visible = grid[i][j];
                    visible++;
                }
                j++;
            }
            if (visible != rowleft[i]) {
                return false;
            }
        }

        // Vérifier visibilité de droite
        if (rowright[i] != 0) {
            max_visible = 0;
            visible = 0;
            j = SIZE - 1;
            while (j >= 0) {
                if (grid[i][j] > max_visible) {
                    max_visible = grid[i][j];
                    visible++;
                }
                j--;
            }
            if (visible != rowright[i]) {
                return false;
            }
        }

        i++;
    }

    // Vérifier les colonnes
    i = 0;
    while (i < SIZE) {
        // Vérifier visibilité du haut
        if (upcol[i] != 0) {
            max_visible = 0;
            visible = 0;
            j = 0;
            while (j < SIZE) {
                if (grid[j][i] > max_visible) {
                    max_visible = grid[j][i];
                    visible++;
                }
                j++;
            }
            if (visible != upcol[i]) {
                return false;
            }
        }

        // Vérifier visibilité du bas
        if (downcol[i] != 0) {
            max_visible = 0;
            visible = 0;
            j = SIZE - 1;
            while (j >= 0) {
                if (grid[j][i] > max_visible) {
                    max_visible = grid[j][i];
                    visible++;
                }
                j--;
            }
            if (visible != downcol[i]) {
                return false;
            }
        }

        i++;
    }

    return true;
}
