#include "life.h"


void    fill_tab(t_game g, char tab[g.h][g.l])
{
    int x = 0;
    int y = 0;

    for(int y = 0; y < g.h; y++)
    {
        for (int x = 0; x < g.l; x++)
        {
            tab[y][x] = 0;
        }
    }
    
}

void    print_tab(t_game g, char tab[g.h][g.l])
{
    int x = 0;
    int y = 0;

    for(int y = 0; y < g.h; y++)
    {
        for (int x = 0; x < g.l; x++)
        {
            putchar(tab[x][y] ? 'O' : ' ');
        }
        putchar('\n');
    }
    
}

int is_inside(t_game g, t_pos p)
{
    return (p.x >= 0 && p.x < g.l && p.y >= 0 && p.y < g.h);
}

void    read_key(t_game g, chat tab[g.h][g.l])
{
    char buffer;
    t_pos   n;
    t_play  c;

    c.pos = {0, 0};
    c.pen = 0;

    while (read(0, &buffer, 1) > 0)
    {
        n = c.pos;
        switch(buffer)
      
            case 'w' : n.y--; break; 
            case 's' : n.y++; break; 
            case 'a' : n.x--; break;
            case 'd' : n.x++; break;
            case 'x' :
                       c.pen != c.pen;
                       break ;
        } 
    if (is_inside(g, n))
            c.pos = n;
    if (c.pen)
        tab[c.pos.y][c.pos.x] = 1;
    }

}




int main(int argc, char argv)
{
    if (argc != 4)
        return 1;
    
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
    
    int n = 0;
    int i = 0;
    int x = 0;
    int y = 0;

    for (i = 0; i < g.iter; iter++)
    {
        for (y = 0; y < g.h; y++)
        {
            for (x = 0; x < g.l; x++)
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
    return 0;
}
