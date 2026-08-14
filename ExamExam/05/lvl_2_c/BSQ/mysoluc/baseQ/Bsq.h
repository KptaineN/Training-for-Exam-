#ifndef BSQ_H
#define BSQ_H

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

typedef enum e_err
{
    OK,
    ERR_MAP;
    ERR_ARGS;
    ERR_OPEN;
    ERR_ALLOC;
}   t_err;

typedef struct s_map
{
    int h;
    int l;
    char vide;
    char obs;
    char full;
    char **rows;
    int *dp;
}   t_map;

typedef struct s_best
{
    int size;
    int y;
    int x;
}   t_best;

int     ft_strlen(char *s);
int     is_digit(char c);
int     is_print(char c);
int     min3(int a, int b, int c);
void    free_map(t_map *m, int n);
int     print_error(t_err err);
t_err   parse_header(t_map *m, char *s);
 void	save_best(t_best *best, int value, int y, int x);


#endif
