#ifndef LIFE_H
#define LIFE_H

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct s_pos
{
    int x;
    int y;
}   t_pos;

typedef struct s_play
{
    t_pos   pos;
    int pen;
}   t_play;

typedef struct s_game
{
    int h;
    int l;
    int iter;

}   t_game;




#endif
