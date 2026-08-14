#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

typedef struct s_game
{
	int	h;
	int	v;
	int	iter;
}	t_game;

typedef struct s_pos
{
    int x;
    int y;
}   t_pos;

typedef struct s_cursor
{
    t_pos   pos;
	int	    pen;
}	t_cursor;

static void	fill_tab(t_game g, char tab[g.h][g.v])
{
	int	y;
	int	x;

	for (y = 0; y < g.h; y++)
		for (x = 0; x < g.v; x++)
			tab[y][x] = 0;
}

static void	print_tab(t_game g, char tab[g.h][g.v])
{
	int	y;
	int	x;

	for (y = 0; y < g.h; y++)
    {
		for (x = 0; x < g.v; x++)
			putchar(tab[y][x] ? '0' : ' ');
        putchar('\n');
    }
}

static int  voisin(t_game g, char tab[g.h][g.v], int y, int x)
{
    int _y = 0;
    int _x = 0;
    int _n = 0;

    for(_y = -1; _y <= 1; _y++)
    {
        for(_x = -1; _x <= 1; _x++)
        {
            if (_y == 0 && _x == 0)
                continue ;
            if (y + _y >= 0 && y + _y < g.h && x + _x >= 0 && x + _x < g.v)
                _n += tab[y + _y][x + _x];
        }
    }
    return (_n);
}

static int  is_inside(t_game g, t_pos p)
{
    return (p.x >= 0 && p.x < g.v && p.y >= 0 && p.y < g.h);
}

//int read(int fileDescriptor, void *buffer, size_t bytesToRead)
//STDIN_FILENO IN = 0 | OUT = 1
static  void    read_key(t_game g, char tab[g.h][g.v])
{

    char    buff;
    t_cursor   c;
    t_pos   next;

    c.pos = (t_pos){0, 0};
    c.pen = 0;

    while (read(0, &buff, 1) > 0)
    {
        next = c.pos;
        switch(buff)
        {
            case 'w': next.y--; break ;
            case 's': next.y++; break ;
            case 'a': next.x--; break ;
            case 'd': next.x++; break ;
            case 'x':
                      c.pen = !c.pen;
                      break ;
        }
        if (is_inside(g, next))
            c.pos = next;
        if (c.pen)
            tab[c.pos.y][c.pos.x] = 1;
    }

}

char	life_rule(int alive, int n)
{
	if (alive)
		return (n == 2 || n == 3);
	return (n == 3);
}

int	main(int argc, char **argv)
{
	t_game	g;
	int		i = 0;
	int		x = 0;
	int		y = 0;
	int		n = 0;

	if (argc != 4)
		return (1);
	g.h = atoi(argv[1]);
	g.v = atoi(argv[2]);
	g.iter = atoi(argv[3]);
	if (g.h <= 0 || g.v <= 0 || g.iter < 0)
		return (1);

	char tab[g.h][g.v];
	char ntab[g.h][g.v];

	fill_tab(g, tab);
	read_key(g, tab);

	for(i = 0; i < g.iter; i++)
	{
		for (y = 0; y < g.h; y++)
		{
			for (x = 0; x < g.v; x++)
			{
				n = voisin(g, tab, y, x);
				ntab[y][x] = life_rule(tab[y][x], n);
			}
		}
		for (y = 0; y < g.h; y++)
			for (x = 0; x < g.v; x++)
				tab[y][x] = ntab[y][x];
	}

	print_tab(g, tab);
	return (0);
}
