/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   header.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 15:17:51 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 16:51:42 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#ifndef HEADER_R
#define HEADER_R
#define SIZE 4

//fonction prototype

bool check_constraints(int **grid, int *upcol, int *downcol, int *rowleft, int *rowright);

bool solve_puzzle(int **grid, int row, int col, int *upcol, int *downcol, int *rowleft, int *rowright);

int is_valid(int **grid, int row, int col, int num);

void    print_final_grid(int **grid);

int     **init_grid(void);

void    enforce_rules(int **grid, int *upcol, int *downcol, int *rowleft, int *rowright);

void    grid_free(int **grid);

void    print_grid(int **grid);

void    ft_putchar(char c);

int     check_visibility(int **grid, int *upcol, int *downcol, int *leftrow, int *rightrow);

int     solve(int **grid, int *upcol, int *downcol, int *leftrow, int *rightrow, int row, int col);

#endif

