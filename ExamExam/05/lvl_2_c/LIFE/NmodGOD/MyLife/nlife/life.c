#include "life.h"


void    fill_tab(t_game g, char tab[g.h][g.l])
{
    int x = 0;
    int y = 0;

    for(y = 0; y < g.h; y++)
    {
        for (x = 0; x < g.l; x++)
        {
            tab[y][x] = 0;

        }
    }
}

void    print_tab(t_game g, char tab[g.h][g.l])
{
    int x = 0;
    int y = 0;

    for(y = 0; y < g.h; y++)
    {
        for (x = 0; x < g.l; x++)
        {
            putchar(tab[y][x] ? 'O' : ' ');
        }
    putchar('\n');
    }
}


int     is_inside(t_game g, t_pos p)
{
    return (p.y >= 0 && p.y < g.h && p.x >= 0 && p.x < g.l);
}

void    read_key(t_game g, char tab[g.h][g.l])
{
    char buffer;
    t_pos   n;
    t_play  c;

    c.pos = (t_pos){0, 0};
    c.pen = 0;
    
    while (read(0, &buffer, 1) > 0)
    {
        n = c.pos;
        switch(buffer)
        {
            case 'w' : n.y--; break ;
            case 'a' : n.x--; break ;
            case 's' : n.y++; break ;
            case 'd' : n.x++; break ;
            case 'x' :
                       c.pen = !c.pen;
                       break;
        }
        if (is_inside(g, n))
            c.pos = n;
        if (c.pen)
            tab[c.pos.y][c.pos.x] = 1;
    }
}

char     life_rule(int alive, int n)
{
    if (alive)
        return (n == 2 || n == 3);
    return (n == 3);
}

int     voisin(t_game g, char tab[g.h][g.l], int y, int x)
{
    int nx = 0;
    int ny = 0;
    int n = 0;
    t_pos p;

    for(ny = -1; ny <= 1; ny++)
    {
        for(nx = -1; nx <= 1; nx++)
        {
            if (ny == 0 && nx == 0)
                continue ;
            p.y = y + ny;
            p.x = x + nx;
            if (is_inside(g, p))
                n += tab[p.y][p.x];
        }   
    }
    return n;
}



int main(int argc, char **argv)
{
    if (argc != 4)
        return (1);

    t_game g;
    g.l = atoi(argv[1]);
    g.h = atoi(argv[2]);
    g.iter = atoi(argv[3]);

    if (g.h <= 0 || g.l <= 0 || g.iter < 0)
        return 1;

    char tab[g.h][g.l];
    char ntab[g.h][g.l];
    fill_tab(g, tab);
    read_key(g, tab);
    int i = 0;
    int y = 0;
    int x = 0;
    int n = 0;
    for (i = 0; i < g.iter; i++)
    {
        for (y = 0; y < g.h; y++)
        {
            for(x = 0; x < g.l; x++)
            {
                n = voisin(g, tab, y, x);
                ntab[y][x] = life_rule(tab[y][x], n);
            }
        }
        for (y = 0; y < g.h; y++)
        {
            for (x = 0; x < g.l; x++)
            {
                tab[y][x] = ntab[y][x];
            }

        }
    }
    print_tab(g, tab);

    
    return (0);
}
