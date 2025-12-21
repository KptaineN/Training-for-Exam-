#ifndef BSQ_H 
# define BSQ_H

#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

typedef struct s_bsq
{
	int hauteur;
	int largeur;
	char vide;
	char obs;
	char full;
	char **map; // h lignes, chacune w chars (sans '\n')
		  
}	t_bsq

typedef struct s_best
{
	int size;
	int bord_i;
	int bord_j;

}	t_best;

// reader 
int	read_all_fd(int fd, char **out, size_t *out_len);

// parser
int	parse_bsq(char *buf, size_t len, t_bsq *bsq);

// solver
int	solve_bsq(t_bsq *bsq, t_best *best);

// aplly_print
void	apply_square(t_bsq *bsq, t_best best);
void	print_map(t_bsq *bsq);

// free
void	free_bsq(t_bsq *bsq);

// utils
void	ft_pustr_fd(const char *str, int fd);

#endif


