/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   final_soluc.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/15 16:21:23 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 16:24:37 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>

void	print_final_grid(int **grid);

int	**init_grid(void);

int	respect_visibility_constraints(int **grid, int *upcol, int *downcol, int *rowleft, int *rowright)
{
	int visible_count, max_value, i, j;
	// Vérification des contraintes pour chaque ligne
	for (i = 0; i < 4; i++)
	{
		// Check rowleft
		visible_count = 1;
		max_value = grid[i][0];
		for (j = 1; j < 4; j++)
		{
			if (grid[i][j] > max_value)
			{
				max_value = grid[i][j];
				visible_count++;
			}
		}
		if (rowleft[i] && visible_count != rowleft[i])
			return (0);
		// Check rowright
		visible_count = 1;
		max_value = grid[i][3];
		for (j = 2; j >= 0; j--)
		{
			if (grid[i][j] > max_value)
			{
				max_value = grid[i][j];
				visible_count++;
			}
		}
		if (rowright[i] && visible_count != rowright[i])
			return (0);
	}
	// Vérification des contraintes pour chaque colonne
	for (j = 0; j < 4; j++)
	{
		// Check upcol
		visible_count = 1;
		max_value = grid[0][j];
		for (i = 1; i < 4; i++)
		{
			if (grid[i][j] > max_value)
			{
				max_value = grid[i][j];
				visible_count++;
			}
		}
		if (upcol[j] && visible_count != upcol[j])
			return (0);
		// Check downcol
		visible_count = 1;
		max_value = grid[3][j];
		for (i = 2; i >= 0; i--)
		{
			if (grid[i][j] > max_value)
			{
				max_value = grid[i][j];
				visible_count++;
			}
		}
		if (downcol[j] && visible_count != downcol[j])
			return (0);
	}
	return (1);
}
int	is_valid(int **grid, int row, int col, int num)
{
	for (int x = 0; x < 4; x++)
	{
		if (grid[row][x] == num || grid[x][col] == num)
			return (0);
	}
	return (1);
}
int	solve_skyscraper(int **grid, int *upcol, int *downcol, int *rowleft, int *rowright, int row, int col)
{
	if (row == 4)
		return (respect_visibility_constraints(grid, upcol, downcol, rowleft, rowright));
	if (col == 4)
		return (solve_skyscraper(grid, upcol, downcol, rowleft, rowright, row + 1, 0));
	if (grid[row][col] != 0)
		return (solve_skyscraper(grid, upcol, downcol, rowleft, rowright, row, col + 1));
	for (int num = 1; num <= 4; num++)
	{
		if (is_valid(grid, row, col, num))
		{
			grid[row][col] = num;
			if (solve_skyscraper(grid, upcol, downcol, rowleft, rowright, row, col + 1))
				return (1);
			grid[row][col] = 0;
		}
	}
	return (0);
}
int	main(void)
{
	int input[16] = {4, 3, 2, 1, 1, 2, 2, 2, 4, 3, 2, 1, 1, 2, 2, 2};
	int upcol[4], downcol[4], rowleft[4], rowright[4];
	int **grid;
	int i;
	i = 0;
	while (i < 4)
	{
		upcol[i] = input[i];
		downcol[i] = input[i + 4];
		rowleft[i] = input[i + 8];
		rowright[i] = input[i + 12];
		i++;
	}
	grid = init_grid();
	if (solve_skyscraper(grid, upcol, downcol, rowleft, rowright, 0, 0))
		print_final_grid(grid);
	else
		write(1, "Error\n", 6);
	i = 0;
	while (i < 4)
	{
		free(grid[i]);
		i++;
	}
	free(grid);
	return (0);
}
