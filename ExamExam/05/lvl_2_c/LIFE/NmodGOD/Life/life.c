#include "life.h"

void   fill_tab(t_game g, char tab[g.hauteur][g.largeur])
{
    int x;
    int y;

    for (y = 0; y < g.hauteur; y++)
        for (x = 0; x < g.largeur; x++)
            tab[y][x] = 0;
}

void    print_tab(t_game g, char tab[g.hauteur][g.largeur])
{
    int x;
    int y;

	for (y = 0; y < g.hauteur; y++)
    {
		for (x = 0; x < g.largeur; x++)
            putchar(tab[y][x] ? 'O' : ' ');
        putchar('\n');
    }
}

int    voisin(t_game g, char tab[g.hauteur][g.largeur], int y, int x)
{
    int     ny = 0;
    int     nx = 0;
    int     n = 0;

    for (ny = -1; ny <= 1; ny++)
    {
        for (nx = -1; nx <= 1; nx++)
        {
            if (ny == 0 && nx == 0)
                continue ;
            if (y + ny >= 0 && y + ny < g.hauteur && x + nx >= 0 && x + nx < g.largeur)
                n += tab[y + ny][x + nx];
        }
    }
    return (n);
}

int     is_inside(t_game g, t_pos p)
{
    return (p.x >= 0 && p.x < g.largeur && p.y >= 0 && p.y < g.hauteur);
}

void    read_key(t_game g, char tab[g.hauteur][g.largeur])
{
    char    buffer;
    t_play  c;
    t_pos   n;

    c.pos = (t_pos){0, 0};
    c.pen = 0;

    while (read(0, &buffer, 1) > 0)
    {
        n = c.pos;
        switch (buffer)
        {
            case 'w' : n.y--; break ;
            case 's' : n.y++; break ;
            case 'a' : n.x--; break;
            case 'd' : n.x++; break;
            case 'x' :
                       c.pen = !c.pen;
                       break ;
        }
        if (is_inside(g, n))
            c.pos = n;
        if (c.pen)
            tab[c.pos.y][c.pos.x] = 1;
    }
}


char    life_rule(int alive, int n)
{
    if (alive)
        return (n == 2 || n == 3);
    return (n == 3);
}

int main(int argv, char *argc[])
{   if (argv != 4)
        return (1);
   
    t_game g;
    g.largeur = atoi(argc[1]); //horizontal
    g.hauteur = atoi(argc[2]); //vertical
    g.iter = atoi(argc[3]);
    if (g.hauteur <= 0 || g.largeur <= 0 || g.iter < 0)
        return (1);
    
    char tab[g.hauteur][g.largeur];
    char ntab[g.hauteur][g.largeur];

    fill_tab(g, tab);
    read_key(g, tab);

    int i = 0;
    int y = 0;
    int x = 0;
    int n = 0;
    for(i = 0; i < g.iter; i++)
    {
        for (y = 0; y < g.hauteur; y++)
        {
            for (x = 0; x < g.largeur; x++)
            {
                n = voisin(g, tab, y, x);
                ntab[y][x] = life_rule(tab[y][x], n);
            }
        }
        for (y = 0; y < g.hauteur; y++)
            for (x = 0; x < g.largeur; x++)
                    tab[y][x] = ntab[y][x];
    }
    print_tab(g, tab);
    return (0);
}
