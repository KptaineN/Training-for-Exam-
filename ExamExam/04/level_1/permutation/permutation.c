
/*
 
Nom de l'exercice : permutations

Fichiers attendus : *.c *.h
Fonctions autorisées : puts, malloc, calloc, realloc, free, write
---------------------------------------------------------------

Écrivez un programme qui affichera toutes les permutations d'une chaîne donnée en argument.

Les solutions doivent être données par ordre alphabétique.

Nous ne testerons pas votre programme avec des chaînes contenant des doublons (par exemple : 'abccd')

Par exemple, cela devrait fonctionner :
$> ./permutations a | cat -e
a$
$> ./permutations ab | cat -e
ab$
ba$
$> ./permutations abc | cat -e
abc$
acb$
bac$
bca$
cab$
cba$

 */

// Write your C code here

#include <stdlib.h>
#include <unistd.h>

void    swap(char *a, char *b)
{
    char tmp;
    tmp = *a;
    *a = *b;
    *b = tmp;
}

void    ft_sorted(char *str)
{
    int i = 0;
    int  len = 0;
    while (str[len])
        len++;
    while (i < len - 1)
    {
        int j = 0;
        while (j < len - i - 1)
        {
            if (str[i] > str[j + 1])
                swap(&str[j], &str[j + 1]);
            j++;
        }
        i++;
    }
}

void    permutation(char *str, char *resu, int *used, int flag, int len)
{
    int i = 0;
    if (flag == len)
    {
        i = 0;
        while (i < len)
            {
                write(1, &resu[i], 1);
                i++;
            }
            write(1, "\n", 1);
            return ;
    }
    i = 0;
    while (i < len)
    {
        if(used[i])
            continue;
        used[i] = 1;
        resu[flag] = str[i];
        permutation(str, resu, used, flag + 1, len);
        used[i] = 0;
        i++;
    }
}

int main(int argc, char **argv)
{
    int i = 0;
    int len = 0;
    char *resu = NULL;
    int *used = NULL;

    if (argc != 2)
        return 1;
    while (argv[1][i])
        i++;
    len = i;
    resu = malloc(len + 1);
    used = calloc(len, sizeof(int));
    ft_sorted(argv[1]);
    permutation(argv[1], resu, used, 0, len);
    free(resu);
    free(used);
    
    return 0;
}
