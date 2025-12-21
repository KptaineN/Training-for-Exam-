#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

typedef struct s_bsq
{
	int height, width;
	char empty, obs, full;
	char *buffer;
	char **map;
}	t_bsq;

typedef struct s_best
{
	int size, br_i, br_j;
}	t_best;

static void	ft_putstr(const char *str)
{
	size_t i = 0;

	while(str && str[i]) i++;
	write(1, str, i);
}

static int is_print(char c)
{
	return (c >= 32 && c <= 126);
}

static int	min3(int a, int b, int c)
{
	int min = a;
	if (b < min) min = b;
	if (c < min) min = c;
	return min;
}

static int grow(char **b, size_t *cap, size_t need_it)
{
	size_t nc = (*cap ? *cap : 4096), i = 0;
	char *nb;

	while (nc < need_it) nc *= 2;
	nb = (char *)malloc(nc);
	if (!nb) return (1);
	while (i < *cap) {nb[i] = (*b)[i]; i++; }
	free(*b);
	*b = nb;
	*cap = nc;
	return (0);
}


static int read_all(int fd, char **out, size_t *len)
{
	char tmp[4096];
	ssize_t	r;
	char *buffer = NULL;
	size_t L = 0, cap = 0, i;

	while ((r = read(fd, tmp, sizeof(tmp))) > 0)
	{
		if (grow(&buffer, &cap, L + (size_t)r + 1))
			return (free(buffer), 1);
		i = 0;
		while (i < (size_t)r)
		{
			buffer[L + i] = tmp[i];
			i++;	
		}
		L += (size_t)r;
	}
	if (r < 0) return (free(buffer), 1);
	if (grow(&buffer, &cap, L + 1)) return (free(buffer), 1);
	buffer[L] = '\0';
	*out = buffer;
	*len = L;
	return (0);
}


static int parse_header(t_bsq *bsq, char *line, int n)
{
	int i = 0, rows = 0;

	if (n < 4) return 1;

	bsq->empty = line[n - 3];
	bsq->obs   = line[n - 2];
	bsq->full  = line[n - 1];

	if(!is_print(bsq->empty) || !is_print(bsq->obs) || !is_print(bsq->full))
	       return (1);
	if (bsq->empty == bsq->obs || bsq->empty == bsq->full || bsq->obs == bsq->full)
		return (1);
	while (i < n - 3)
	{
		if (line[i] < '0' || line[i] > '9')
			return (1);
		rows = rows * 10 + (line[i] - '0');
		i++;
	}
	if (rows <= 0) return (1);
	bsq->height = rows;
	return (0);
}


static int parse_map(t_bsq *bsq, char *buffer, size_t len)
{
	size_t i = 0, start;
	int header_len, row, width = -1, k;

	while (i < len && buffer[i] != '\n') i++;
	if (i >= len || buffer[i] != '\n') return (1);
	header_len = (int)i;
	if (parse_header(bsq, buffer, header_len)) return (1);
	i++; // skip '\n'
	
	bsq->map = (char**)malloc(sizeof(char*) * (size_t)bsq->height);
	if (!bsq->map) return (2);

	row = 0;
	while (row < bsq->height)
	{
		start = i;
		while (i < len && buffer[i] != '\n') i++;
		if (i >= len || buffer[i] != '\n') return (1);
		if (width == -1) 
			width = (int)(i - start);
		else if (width != (int)(i - start)) return (1);
		if (width <= 0) return (1);

		for (k = 0; k < width; k++)
		{
			char c = buffer[start + (size_t)k];
			if (c != bsq->empty && c != bsq->obs) return (1);
		}
		bsq->map[row] = &buffer[start];
		buffer[i] = '\0';
		i++;
		row++;
	}
	if (i != len) return (1);
	bsq->width = width;
	return (0);
}


static int better_posi(int i, int j, int size, t_best *best)
{
	int nt = i - size + 1;
	int nl = j - size + 1;
	int ot = best->br_i - best->size + 1;
	int ol = best->br_j - best->size + 1;
	return (nt < ot || (nt == ot && nl < ol));
}


static int solve(t_bsq *bsq, t_best *best)
{
	int *prev = (int*)malloc(sizeof(int) * (size_t)bsq->width);
	int *cur = (int*)malloc(sizeof(int) * (size_t)bsq->width);

	int i, j;

	if (!prev || !cur) return (free(prev), free(cur), 1);
	for (j = 0; bsq->width; j++) prev[j] = 0;

	best->size = 0;
	best->br_i = 0;
	best->br_j = 0;

	for (i = 0; i < bsq->height; i++)
	{
		for (j = 0; j < bsq->width; j++) 
			cur[j] = 0;
		for (j = 0; j < bsq->width; j++)
		{
			if (bsq->map[i][j] == bsq->obs)
				cur[j] = 0;
			else if (i == 0 || j == 0)
				cur[j] = 1;
			else
				cur[j] = 1 + min3(prev[j], cur[j - 1], prev[j - 1]);
			if (cur[j] > best->size)
			{
				best->size = cur[j];
				best->br_i = i;
				best->br_j = j;
			} else if (cur[j] == best->size && best->size > 0)
			{
				if (better_posi(i, j, cur[j], best))
				{
					best->br_i = i;
					best->br_j = j;
				}
			}
		}
		int *tmp = prev;
		prev = cur;
		cur = tmp;
	}
	free(prev);
	free(cur);
	return (0);
}

static void	apply(t_bsq *bsq, t_best best)
{
	int top, left;

	if (best.size <= 0) return;
	top = best.br_i - best.size + 1;
	left = best.br_j - best.size + 1;
	for (int i = top; i <= best.br_i; i++)
		for (int j = left; j <= best.br_j; j++)
			bsq->map[i][j] = bsq->full;
}


static void	print_map(t_bsq *bsq)
{
	for (int i = 0; i < bsq->height; i++)
	{
		write(1, bsq->map[i], (size_t)bsq->width);
		write(1, "\n", 1);
	}
}

static void cleanup(t_bsq *bsq)
{
	free(bsq->map);
	free(bsq->buffer);
}


int	main(int argc, char *argv[])
{
	int fd = 0;
	size_t len = 0;
	t_bsq bsq;
	t_best best;

	bsq.map = NULL;
	bsq.buffer = NULL;

	if (argc > 2) return (ft_putstr("Error : too many agr\n"), 1);
	if (read_all(fd, &bsq.buffer, &len)) return (ft_putstr("Error : reading fail\n"), 1);
	if (argc == 2) close(fd);
	int	parse = parse_map(&bsq, bsq.buffer, len);
	if (parse == 2) return (free(bsq.buffer),ft_putstr("Error : alocation fail\n"), 1);
	if (parse != 0) return (free(bsq.buffer),ft_putstr("Error : map fail\n"), 1);

	if (solve(&bsq, &best))
		return (cleanup(&bsq), ft_putstr("Error : alocation fail\n"), 1);
	apply(&bsq, best);
	print_map(&bsq);
	cleanup(&bsq);
	return (0);
}












/*
if (argc == 2)
{
    fd = open(argv[1], O_RDONLY);
    if (fd < 0) return (ft_putstr("Error : open fail\n"), 1);
}
if (read_all(fd, &bsq.buffer, &len)) ...
if (argc == 2) close(fd);

*/




























