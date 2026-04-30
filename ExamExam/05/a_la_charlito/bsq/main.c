/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chboegne <chboegne@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 09:39:32 by chboegne          #+#    #+#             */
/*   Updated: 2026/02/10 10:44:23 by chboegne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void ft_save_value_if_superior(t_struct *s, int yA, int xA, int yB, int xB) {
    int square = (yB - yA) * (xB - xA);
    if (square > s->area.square) {
        s->area.xA = xA;
        s->area.yA = yA;
        s->area.xB = xB;
        s->area.yB = yB;
        s->area.square = square;
    }
}

void ft_max_square_from_xA_yA(t_struct *s, int yA, int xA, int yB, int xB) {
    int yC;
    int xC;
    while (s->map[yB] && s->map[yB][xB]) {
        yC = yB;
        xC = xB;
        while (yC > yA && s->map[yC][xB] != s->obstacle) {
            yC--;
        }
        while (xC > xA && s->map[yB][xC] != s->obstacle) {
            xC--;
        }
        if (s->map[yC][xB] == s->obstacle) {
            break;
        }
        if (s->map[yB][xC] == s->obstacle) {
            break;
        }
        yB++;
        xB++;
    }
    ft_save_value_if_superior(s, yA, xA, yB, xB);
}


void ft_try(t_struct *s) {
    int yA = 0;
    int xA;
    int yB = 0;
    int xB;
    while (s->map[yA]) {
        xA = 0;
        xB = 0;
        while (s->map[yA][xA]) {
            ft_max_square_from_xA_yA(s, yA, xA, yB, xB);
            xA++;
            xB++;
        }
        yA++;
        yB++;
    }
}

void ft_draw(t_struct *s) {
    int x = s->area.xA;
    while (s->area.yA < s->area.yB) {
        s->area.xA = x;
        while (s->area.xA < s->area.xB) {
            s->map[s->area.yA][s->area.xA] = s->full;
            s->area.xA++;
        }
        s->area.yA++;
    }
}

int main(int argc, char **argv) {
    int mapArgc = 1;
    while (mapArgc < argc) {
            t_struct *s = malloc(sizeof(t_struct));
        if (!s) {
            return (fprintf(stderr, "%s", "MALLOC STRUCT"));
        }
        ft_init_struct(s);
        if (ft_save_file_in_struct(s, argv[mapArgc]) == false ||
            ft_save_data(s) == false ||
            ft_parse_data(s) == false) {
            return (ft_free(s), fprintf(stderr, "%s", "MAP ERROR"));
        }
        ft_try(s);
        ft_draw(s);
        for (int i = 0; s->map && s->map[i]; i++)
            printf("%s\n", s->map[i]);
        printf("\n");
        ft_free(s);
        mapArgc++;
    }
    
    return 0;
}
