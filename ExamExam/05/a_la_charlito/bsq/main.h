/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chboegne <chboegne@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 09:39:16 by chboegne          #+#    #+#             */
/*   Updated: 2026/02/06 14:19:03 by chboegne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_H
#define MAIN_H

#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct s_area {
    int xA;
    int yA;
    int xB;
    int yB;
    int square;
} t_area;

typedef struct s_struct {
    int nLines;
    int nColumn;
    char empty;
    char obstacle;
    char full;
    char *data;
    char **map;
    t_area area;
} t_struct;

// TOOLS.C

void ft_free(t_struct *s);
void ft_init_struct(t_struct *s);
int ft_strlen(char *str);
char *ft_strdup(char *str);
int ft_pass_space(char *str, int i);


// PARSE.C
bool ft_save_file_in_struct(t_struct *s, char *file);
bool ft_save_data(t_struct *s);
bool ft_parse_data(t_struct *s);

#endif
