/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chboegne <chboegne@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 17:58:38 by chboegne          #+#    #+#             */
/*   Updated: 2026/02/07 22:37:37 by chboegne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

char *ft_read(void) {
    char buf[2];
    char *new = NULL;
    size_t total = 0;
    size_t bytes;
    while ((bytes = read(0, buf, 1)) > 0) {
        char *tmp = realloc(new, total + 2);
        if (!tmp) {
            free(new);
            return (NULL);
        }
        new = tmp;
        new[total] = buf[0];
        new[++total] = '\0';
    }
    new[total - 1] = '\0';
    return (new);
}

char **ft_create_map(int width, int height) {
    char **map = malloc(sizeof(char *) * (height + 1));
    if (!map) {
        return (NULL);
    }
    for (int i = 0; i < height; i++) {
        map[i] = malloc(sizeof(char) * (width + 1));
        if (!map[i]) {
            return (NULL);
        }
        for(int j = 0; j < width; j++) {
            map[i][j] = '.';
        }
        map[i][width] = '\0';
    }
    map[height] = NULL;
    return (map);
}

void ft_free(char **map, char *pen) {
    for (int i = 0; map[i] != NULL; i++) {
        free(map[i]);
    }
    free(map);
    free(pen);
}
