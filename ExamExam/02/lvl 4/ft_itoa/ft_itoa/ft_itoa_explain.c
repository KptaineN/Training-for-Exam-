/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 12:12:18 by nkiefer           #+#    #+#             */
/*   Updated: 2025/02/24 12:13:15 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

// Fonction pour obtenir la longueur du nombre en caractères
static int get_length(int nbr)
{
    int length = 0;
    if (nbr <= 0)
        length++;
    while (nbr != 0)
    {
        nbr /= 10;
        length++;
    }
    return (length);
}

// Fonction pour convertir un chiffre en caractère et l'afficher
static char put_nbr(int n)
{
    char digit;

    if (n >= 10)
        put_nbr(n / 10);
    digit = (n % 10) + '0';
    return (digit);
}

// Fonction principale ft_itoa
char *ft_itoa(int nbr)
{
    char *arr;
    int i = 0;
    int len = get_length(nbr);
    unsigned int num;

    arr = (char *)malloc(sizeof(char) * (len + 1));
    if (!arr)
        return (NULL);
    arr[len] = '\0';

    if (nbr < 0)
    {
        arr[i++] = '-';
        num = -nbr;
    }
    else
        num = nbr;

    while (len > i)
    {
        arr[--len] = put_nbr(num % 10);
        num /= 10;
    }
    return (arr);
}

