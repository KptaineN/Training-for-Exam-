/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   header.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 15:17:51 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 17:32:43 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#ifndef HEADER_R
#define HEADER_R
#define SIZE 6

int     check_visibility(int **grid, int *upcol, int *downcol, int *leftrow, int *rightrow);

void	grid_free(int **grid);

int     **init_grid(void);

int is_valid(int **grid, int row, int col, int num);

void    ft_putchar(char c);

int     solve(int **grid, int *upcol, int *downcol, int *leftrow, int *rightrow, int row, int col);

void    ft_putchar(char c);

void    print_grid(int **grid);
#endif

