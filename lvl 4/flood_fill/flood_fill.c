
typedef struct s_point
{
    int x; // Colonne
    int y; // Ligne
} t_point;

void fill(char **tab, t_point size, t_point cur, char to_fill)
{
    // Vérifie si le point est hors des limites ou non valide
    if (cur.y < 0 || cur.y >= size.y || cur.x < 0 || cur.x >= size.x || tab[cur.y][cur.x] != to_fill)
        return;

    // Remplit la cellule courante
    tab[cur.y][cur.x] = 'F';

    // Appelle récursivement pour chaque direction
    fill(tab, size, (t_point){cur.x - 1, cur.y}, to_fill); // Gauche
    fill(tab, size, (t_point){cur.x + 1, cur.y}, to_fill); // Droite
    fill(tab, size, (t_point){cur.x, cur.y - 1}, to_fill); // Haut
    fill(tab, size, (t_point){cur.x, cur.y + 1}, to_fill); // Bas
}

void flood_fill(char **tab, t_point size, t_point begin)
{
    // Appelle la fonction de remplissage avec le bon caractère initial
    fill(tab, size, begin, tab[begin.y][begin.x]);
}

