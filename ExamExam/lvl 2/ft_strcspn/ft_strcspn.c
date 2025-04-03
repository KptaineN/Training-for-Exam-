size_t	ft_strcspn(const char *s, const char *reject)
{
    size_t count;  // Compteur pour le nombre de caractères parcourus.
    size_t i;      // Index pour parcourir la chaîne `reject`.

    count = 0;     // Initialisation du compteur.
    i = 0;         // Initialisation de l'index pour `reject`.

    while (*s)     // Tant qu'on n'a pas atteint la fin de la chaîne `s`.
    {
        while (reject[i] && *s != reject[i])  // Parcourt `reject` pour chercher une correspondance.
            i++;

        if (reject[i] != '\0')  // Si on a trouvé un caractère de `reject` dans `s`.
            return (count);     // Retourne le compteur actuel (position du premier caractère trouvé).

        i = 0;       // Réinitialise `i` pour recommencer la recherche dans `reject`.
        count++;      // Incrémente le compteur de caractères.
        s++;          // Passe au caractère suivant dans `s`.
    }

    return (count);   // Retourne le nombre total de caractères si aucun n'est trouvé.
}

