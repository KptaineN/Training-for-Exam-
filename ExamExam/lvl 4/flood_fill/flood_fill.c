
typedef struct s_point
{
    int x; // Colonne
    int y; // Ligne
} t_point;

void fill(char **tab, t_point size, t_point position, char to_fill)
{
    // Vérifie si le point est hors des limites ou non valide
    if (position.y < 0 || position.y >= size.y || position.x < 0 || position.x >= size.x || tab[position.y][position.x] != to_fill)
        return;

    // Remplit la cellule courante
    tab[position.y][position.x] = 'F';

    // Appelle récursivement pour chaque direction
    fill(tab, size, (t_point){position.x - 1, position.y}, to_fill); // Gauche
    fill(tab, size, (t_point){position.x + 1, position.y}, to_fill); // Droite
    fill(tab, size, (t_point){position.x, position.y - 1}, to_fill); // Haut
    fill(tab, size, (t_point){position.x, position.y + 1}, to_fill); // Bas
}

void flood_fill(char **tab, t_point size, t_point begin)
{
    // Appelle la fonction de remplissage avec le bon caractère initial
    fill(tab, size, begin, tab[begin.y][begin.x]);
}

