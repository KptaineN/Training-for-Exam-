#ifndef SMART_BSQ_H
# define SMART_BSQ_H
# define _GNU_SOURCE
# include <stdio.h>
# include <stdlib.h>
# include <errno.h>

typedef struct s_best
{
	int	size;
	int	row;
	int	col;
} t_best;

typedef struct s_bsq
{
	int		height;
	int		width;
	char	empty;
	char	obstacle;
	char	full;
	char	**map;
	t_best	best;
} t_bsq;

int		bsq(FILE *stream);

#endif
