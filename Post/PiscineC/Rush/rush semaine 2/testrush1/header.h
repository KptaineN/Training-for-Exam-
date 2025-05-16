/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   header.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/14 15:17:51 by nkiefer           #+#    #+#             */
/*   Updated: 2024/09/15 17:09:28 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#ifndef HEADER_R
#define HEADER_R
#define SIZE 4

//fonction prototype

void    print_final_grid(int **grid);

int     **init_grid(void);

void    enforce_rules(int **grid, int *upcol, int *downcol, int *rowleft, int *rowright);

void    grid_free(int **grid);

#endif

