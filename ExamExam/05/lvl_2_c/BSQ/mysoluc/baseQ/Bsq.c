#include "Bsq.h"

int     ft_strlen(char *str)
{
    int i = 0;
    while (str[i])
        i++;
    return i;
}

int     is_digit(char c)
{
    return (c >= '0' && c <= '9');
}

int     is_print(char c)
{
    return (c >= 32 && c <= 126);
}

int     min3(int a, int b, int c)
{
    if (b < a)
        a = b;
    if (c < a)
        a = c;
    return a;
}

void    free_map(t_map *m, int n)
{
    while (n-- > 0)
        free(m->rows[n]);
    free(m->rows);
    free(m->dp);
    m->rows = NULL;
    m->dp = NULL;
}

int print_error(t_err err)
{
    if (err == ERR_MAP)
        fputs("Error: invalid map\n", stdout);
    else if (err == ERR_ARGS)
        fputs("Error: too many arguments\n", stdout);
    else if (err == ERR_OPEN)
        fputs("Error: allocation failed\n", stdout);
    else if (err == ERR_ALLOC)
        fputs("Error: alocation failed\n", stdout);
    return 1;
}

t_err   parse_header(t_map *m, char *s)
{
    int n;
    int i;
    
    n = ft_strlen(s);
    if (n < 5 || s[n - 1] != '\n')
        return (ERR_MAP);
    s[--n] = '\0';
    m->vide = s[n - 3];
    m->obs = s[n - 2];
    m->full = s[n - 1];
    if (!is_print(m->vide) || !is_print(m->obs) || !is_print(m->full))
        return (ERR_MAP);
    if (m->empty == m->obs || m->empty == m->full || m->obs == m->full) 
        return (ERR_MAP);
    i = 0;
    while (i < n - 3)
    {
        if (!is_digit(s[i])
                return (ERR_MAP);
        m->h = m->h * 10 + s[i] - '0';
        i++;
    }
    if (m->h <= 0)
        return (ERR_MAP);
    return (OK);
}


void    save_best(t_best *best, int value, int y, int x)
{
    if (value > best->size)
    {
        best->size = value;
        best->y = y - value + 1;
        best->x = x - value + 1;
    }
}

/******************************************************************/

static t_err	scan_line(t_map *m, t_best *best, char *line, ssize_t len, int y)
{
	int	x;
	int	diag;
	int	up;

	if (len < 2 || line[len - 1] != '\n')
		return (ERR_MAP);
	line[--len] = '\0';
	if (y == 0)
	{
		m->w = len;
		if (m->w < 1)
			return (ERR_MAP);
		m->dp = calloc(m->w, sizeof(int));
		if (!m->dp)
			return (ERR_ALLOC);
	}
	else if (len != m->w)
		return (ERR_MAP);
	diag = 0;
	for (x = 0; x < m->w; x++)
	{
		up = m->dp[x];
		if (line[x] == m->obs)
			m->dp[x] = 0;
		else if (line[x] == m->empty)
		{
			if (y == 0 || x == 0)
				m->dp[x] = 1;
			else
				m->dp[x] = min3(m->dp[x], m->dp[x - 1], diag) + 1;
			save_best(best, m->dp[x], y, x);
		}
		else
			return (ERR_MAP);
		diag = up;
	}
	return (OK);
}

static t_err	read_header(FILE *fp, t_map *m)
{
	char	*line;
	size_t	cap;
	ssize_t	len;
	t_err	err;

	line = NULL;
	cap = 0;
	len = getline(&line, &cap, fp);
	if (len < 0)
		return (free(line), ERR_MAP);
	err = parse_header(m, line);
	free(line);
	return (err);
}

static t_err	read_and_solve(FILE *fp, t_map *m, t_best *best)
{
	char	*line;
	size_t	cap;
	ssize_t	len;
	t_err	err;
	int		y;

	err = read_header(fp, m);
	if (err != OK)
		return (err);
	m->rows = calloc(m->h, sizeof(char *));
	if (!m->rows)
		return (ERR_ALLOC);
	for (y = 0; y < m->h; y++)
	{
		line = NULL;
		cap = 0;
len = getline(&line, &cap, fp);
		if (len < 0)
			return (free(line), free_map(m, y), ERR_MAP);
		err = scan_line(m, best, line, len, y);
		if (err != OK)
			return (free(line), free_map(m, y), err);
		m->rows[y] = line;
	}
	line = NULL;
	cap = 0;
	if (getline(&line, &cap, fp) != -1)
		return (free(line), free_map(m, m->h), ERR_MAP);
	free(line);
	return (OK);
}

static void	fill_square(t_map *m, t_best best)
{
	int	y;
	int	x;

	for (y = best.y; y < best.y + best.size; y++)
	{
		for (x = best.x; x < best.x + best.size; x++)
			m->rows[y][x] = m->full;
	}
}

static void	print_map(t_map *m)
{
	int	y;

	for (y = 0; y < m->h; y++)
	{
		fputs(m->rows[y], stdout);
		fputs("\n", stdout);
	}
}

int	main(int ac, char **av)
{
	FILE	*fp;
	t_map	m;
	t_best	best;
	t_err	err;

	if (ac > 2)
		return (print_error(ERR_ARGS));
	m = (t_map){0};
	best = (t_best){0};
	fp = stdin;
	if (ac == 2)
	{
		fp = fopen(av[1], "r");
		if (!fp)
			return (print_error(ERR_OPEN));
	}
	err = read_and_solve(fp, &m, &best);
	if (ac == 2)
		fclose(fp);
	if (err != OK)
		return (print_error(err));
	fill_square(&m, best);
	print_map(&m);
	free_map(&m, m.h);
	return (0);
}





