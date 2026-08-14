#ifndef LIFE_H
#define LIFE_H

#include <stdio.h>     // *alloc, free
#include <stdlib.h>   // putchar
#include <unistd.h>  // read

typedef struct s_game
{
	int	hauteur;
	int	largeur;
	int	iter; //iteration
}	t_game;

typedef struct s_pos
{
    int x;
    int y;
}   t_pos;

typedef struct s_play
{
    t_pos   pos;
	int	    pen; //like a booleen 
}	t_play;

void    fill_tab(t_game g, char tab[g.hauteur][g.largeur]);
void    print_tab(t_game g, char tab[g.hauteur][g.largeur]);
int     voisin(t_game g, char tab[g.hauteur][g.largeur], int y, int x);
int     is_inside(t_game g, t_pos p);
void    read_key(t_game g, char tab[g.hauteur][g.largeur]);
char    life_rule(int alive, int n);

#endif

/*
[FR]
Assignment name : life
Expected files : *.c *.h
Allowed functions: atoi, read, putchar, malloc, calloc, realloc, free
--------------------------------------------------------------------------------
Vous devez écrire un programme qui simule le jeu de la vie.
Le prototype de ce programme est le suivant :
./life largeur hauteur itérations
La largeur et la hauteur correspondent aux dimensions du plateau, et itérations au nombre d'itérations du jeu de la vie.
La configuration initiale du plateau sera dessinée par une séquence de commandes saisies dans l'entrée standard.
Imaginez un stylo partant du coin supérieur gauche du plateau.
Chaque commande est un caractère parmi les suivants :
w a s d -> déplacer le stylo vers le haut, la gauche, le bas et la droite.
x -> lever ou abaisser le stylo pour commencer ou arrêter le dessin.
Une fois la fin du fichier atteinte, votre programme doit simuler une partie de la vie sur ce plateau et afficher le résultat dans la sortie standard (chaque case « vivante » sera représentée par le caractère « O », et chaque case « morte » par un espace).
Toute case située en dehors du tableau sera considérée comme « morte ».

[EN]
Assignment name : life
Expected files : *.c *.h
Allowed functions: atoi, read, putchar, malloc, calloc, realloc, free
--------------------------------------------------------------------------------
You must write a program that will simulate a game of life.
The prototype of this program is the following:
./life width height iterations
Width and height are the dimensions of the board and iterations is the number of
iterations of the game of life.
the initial configuration of the board will be drawn by a sequence of commands
in the standard input.
Imagine a pen starting in the top left corner of the board.
Each command is one of these characters:

w a s d -> move the pen up, left, bottom, and right.
x -> lift or lower the pen in order to start or stop drawing.

Once end of file is reached, your program must simulate a game of life on this
board and print the result in stdout (each cell alive will be represented by
the character 'O' and each dead cell will be represented by a space)
each cell outside of the array will be considered dead
Example:
$> echo 'sdxddssaaww' | ./a.out 5 5 0 | cat -e
$
OOO $
O O $
OOO $
$
$> echo 'sdxssdswdxddddsxaadwxwdxwaa' | ./a.out 10 6 0 | cat -e
$
O OOO $
O O $
OOO O $
O OOO $
$
$> echo 'dxss' | ./a.out 3 3 0 | cat -e
O $
O $
O $
$> echo 'dxss' | ./a.out 3 3 1 | cat -e
$
OOO$
$
$> echo 'dxss' | ./a.out 3 3 2 | cat -e
O $
O $
O $
*/
