/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   testsize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/15 11:02:28 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 11:26:59 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include "header.h"
#define SIZE 4 

void	print_final_grid(int **grid)
{
	int		i;
	int		j;
	char	num;
	i = 0;
	while (i < SIZE)
	{
		j = 0;
		while (j < SIZE)
		{
			num = grid[i][j] + '0';
			write(1, &num, 1);
			if (j < (SIZE - 1)
				write(1, " ", 1);
			j++;
		}
		write(1, "\n", 1);
		i++;
	}
}
int	**init_grid(void)
{
	int	**grid;
	int	i;
	int	j;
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
void	enforce_rules(int **grid, int *upcol, int *downcol, int *rowleft, int *rowright)
{
	int i, j;
	i = 0;
	while (i < SIZE)
	{
		if (rowleft[i] == 1)
			grid[i][0] = SIZE;
		if (rowright[i] == 1)
			grid[i][rowright - 1] = SIZE;
		i++;
	}
	j = 0;
	while (j < SIZE)
	{
		if (upcol[j] == 1)
			grid[0][j] = SIZE;
		if (downcol[j] == 1)
			grid[downcol - 1][j] = SIZE;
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
