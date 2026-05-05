#define _GNU_SOURCE
#include "smart_bsq.h"

static int	is_printable(char c)
{
	return (c >= 32 && c <= 126);
}

static int	is_space(char c)
{
	return ((c >= 9 && c <= 13) || c == 32);
}

static int	line_len(char *s)
{
	int i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

static int	min3(int a, int b, int c)
{
	int min;

	min = a;
	if (b < min)
		min = b;
	if (c < min)
		min = c;
	return (min);
}

static void	free_map(t_bsq *b, int used)
{
	int i;

	i = 0;
	while (i < used)
	{
		free(b->map[i]);
		i++;
	}
	free(b->map);
	b->map = NULL;
}

static int	read_number(char *line, int *i, int *out)
{
	int n;

	n = 0;
	while (is_space(line[*i]))
		(*i)++;
	if (line[*i] < '0' || line[*i] > '9')
		return (1);
	while (line[*i] >= '0' && line[*i] <= '9')
	{
		n = n * 10 + line[*i] - '0';
		(*i)++;
	}
	if (n <= 0)
		return (1);
	*out = n;
	return (0);
}

static int	read_symbol(char *line, int *i, char *out)
{
	while (is_space(line[*i]))
		(*i)++;
	if (!is_printable(line[*i]))
		return (1);
	*out = line[*i];
	(*i)++;
	return (0);
}

static int	parse_header(t_bsq *b, char *line, ssize_t nread)
{
	int i;

	if (nread <= 1 || line[nread - 1] != '\n')
		return (1);
	line[nread - 1] = '\0';
	i = 0;
	if (read_number(line, &i, &b->height))
		return (1);
	if (read_symbol(line, &i, &b->empty))
		return (1);
	if (read_symbol(line, &i, &b->obstacle))
		return (1);
	if (read_symbol(line, &i, &b->full))
		return (1);
	while (is_space(line[i]))
		i++;
	if (line[i] != '\0')
		return (1);
	if (b->empty == b->obstacle || b->empty == b->full
		|| b->obstacle == b->full)
		return (1);
	return (0);
}

static int	valid_map_char(t_bsq *b, char c)
{
	return (c == b->empty || c == b->obstacle);
}

static int	store_line(t_bsq *b, char *line, ssize_t nread, int row)
{
	int len;
	int i;

	if (nread <= 1 || line[nread - 1] != '\n')
		return (1);
	line[nread - 1] = '\0';
	len = line_len(line);
	if (len <= 0)
		return (1);
	if (row == 0)
		b->width = len;
	else if (len != b->width)
		return (1);
	i = 0;
	while (line[i])
	{
		if (!valid_map_char(b, line[i]))
			return (1);
		i++;
	}
	b->map[row] = line;
	return (0);
}

static int	read_map(t_bsq *b, FILE *stream)
{
	char	*line;
	size_t	cap;
	ssize_t	nread;
	int		row;

	line = NULL;
	cap = 0;
	nread = getline(&line, &cap, stream);
	if (nread == -1 || parse_header(b, line, nread))
		return (free(line), 1);
	free(line);
	b->map = malloc(sizeof(char *) * b->height);
	if (!b->map)
		return (2);
	row = 0;
	while (row < b->height)
	{
		line = NULL;
		cap = 0;
		nread = getline(&line, &cap, stream);
		if (nread == -1 || store_line(b, line, nread, row))
			return (free(line), free_map(b, row), 1);
		row++;
	}
	line = NULL;
	cap = 0;
	if (getline(&line, &cap, stream) != -1)
		return (free(line), free_map(b, row), 1);
	free(line);
	return (0);
}

static void	update_best(t_bsq *b, int size, int row, int col)
{
	if (size > b->best.size)
	{
		b->best.size = size;
		b->best.row = row;
		b->best.col = col;
	}
}

static int	solve(t_bsq *b)
{
	int *prev;
	int *cur;
	int *tmp;
	int i;
	int j;

	prev = calloc(b->width, sizeof(int));
	cur = calloc(b->width, sizeof(int));
	if (!prev || !cur)
		return (free(prev), free(cur), 1);
	i = 0;
	while (i < b->height)
	{
		j = 0;
		while (j < b->width)
		{
			if (b->map[i][j] == b->obstacle)
				cur[j] = 0;
			else if (i == 0 || j == 0)
				cur[j] = 1;
			else
				cur[j] = 1 + min3(prev[j], cur[j - 1], prev[j - 1]);
			update_best(b, cur[j], i, j);
			j++;
		}
		tmp = prev;
		prev = cur;
		cur = tmp;
		j = 0;
		while (j < b->width)
			cur[j++] = 0;
		i++;
	}
	free(prev);
	free(cur);
	return (0);
}

static void	draw_square(t_bsq *b)
{
	int top;
	int left;
	int i;
	int j;

	top = b->best.row - b->best.size + 1;
	left = b->best.col - b->best.size + 1;
	i = top;
	while (i < top + b->best.size)
	{
		j = left;
		while (j < left + b->best.size)
			b->map[i][j++] = b->full;
		i++;
	}
}

static void	print_map(t_bsq *b)
{
	int i;

	i = 0;
	while (i < b->height)
	{
		fprintf(stdout, "%s\n", b->map[i]);
		i++;
	}
}

int	bsq(FILE *stream)
{
	t_bsq b;
	int ret;

	b.height = 0;
	b.width = 0;
	b.empty = 0;
	b.obstacle = 0;
	b.full = 0;
	b.map = NULL;
	b.best.size = 0;
	b.best.row = 0;
	b.best.col = 0;
	ret = read_map(&b, stream);
	if (ret == 1)
		return (fputs("map error\n", stderr), 1);
	if (ret == 2 || solve(&b))
		return (free_map(&b, b.height), fputs("malloc error\n", stderr), 1);
	draw_square(&b);
	print_map(&b);
	free_map(&b, b.height);
	return (0);
}

int	main(int argc, char **argv)
{
	FILE	*stream;
	int		i;
	int		status;

	status = 0;
	if (argc == 1)
		return (bsq(stdin));
	i = 1;
	while (i < argc)
	{
		stream = fopen(argv[i], "r");
		if (!stream)
		{
			fputs("map error\n", stderr);
			status = 1;
		}
		else
		{
			if (bsq(stream))
				status = 1;
			fclose(stream);
		}
		if (i + 1 < argc)
			fprintf(stdout, "\n");
		i++;
	}
	return (status);
}
