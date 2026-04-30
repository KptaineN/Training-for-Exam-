/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chboegne <chboegne@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 17:57:12 by chboegne          #+#    #+#             */
/*   Updated: 2026/02/08 17:39:26 by chboegne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void ft_fill_map(char *pen, char **map, int width, int height) {
    int w = 0;
    int h = 0;
    int draw = 0;
    for (int i = 0; pen[i]; i++) {
        switch (pen[i]) {
            case 'x': draw++; break;
            case 'w': h--; break;
            case 's': h++; break;
            case 'a': w--; break;
            case 'd': w++; break;
            default: break;
        }
        if (draw % 2 == 1 && w >= 0 && h >= 0 && w < width && h < height) {
            map[h][w] = 'O'; }
    }
}

// Any live cell with fewer than two live neighbours dies, as if by underpopulation.
// Any live cell with two or three live neighbours lives on to the next generation.
// Any live cell with more than three live neighbours dies, as if by overpopulation.
// Any dead cell with exactly three live neighbours becomes a live cell, as if by reproduction.

int ft_neighbours(char **map, int width, int height, int w, int h) {
    int n = 0;
    if (h > 0 && map[h - 1][w] == 'O') n++;
    if (h < height - 1 && map[h + 1][w] == 'O') n++;
    if (w > 0 && map[h][w - 1] == 'O') n++;
    if (w < width && map[h][w + 1] == 'O') n++;
    if (w > 0 && h > 0 && map[h - 1][w - 1] == 'O') n++;
    if (w < width && h < height - 1 && map[h + 1][w + 1] == 'O') n++;
    if (w < width && h > 0 && map[h - 1][w + 1] == 'O') n++;
    if (w > 0 && h < height - 1 && map[h + 1][w - 1] == 'O') n++;
    return (n);
}

void ft_iteration(char **map, int width, int height, int iteration) {
    int n;
    int tab[height][width];
    for (int k = 0; k < iteration; k++) {
        for (int h = 0; map[h]; h++) {
            for (int w = 0; map[h][w]; w++) {
                n = ft_neighbours(map, width, height, w, h);
                tab[h][w] = n;
            }
        }
        for (int h2 = 0; map[h2]; h2++) {
            for (int w2 = 0; map[h2][w2]; w2++) {
                if (tab[h2][w2] < 2 || tab[h2][w2] > 3) {
                    map[h2][w2] = '.';
                } else if (tab[h2][w2] == 3) {
                    map[h2][w2] = 'O';
                }
            }
        }
        printf("\033[H");
        for (int i = 0; map[i]; i++) {
            printf("%s\n", map[i]);
        }
        usleep(500000);
    }
}

int main(int argc, char **argv) {
    if (argc != 4) {
        return (printf("WRONG ARGUMENT"), 1);
    }
    char *pen = ft_read();
    if (!pen) {
        return (printf("FT_READ ERROR"), 1);
    }
    int width = atoi(argv[1]);
    int height = atoi(argv[2]);
    char **map = ft_create_map(width, height);
    if (!map) {
        return (printf("FT_CREATE_MAP ERROR"), 1);
    }
    ft_fill_map(pen, map, width, height);
    int iteration = atoi(argv[3]);
    for (int i = 0; map[i]; i++) {
        printf("%s\n", map[i]);
    }
    ft_iteration(map, width, height, iteration);
    ft_free(map, pen);
    return (0);
}
