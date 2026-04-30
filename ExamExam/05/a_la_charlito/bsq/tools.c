/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chboegne <chboegne@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 09:39:35 by chboegne          #+#    #+#             */
/*   Updated: 2026/02/17 14:39:30 by chboegne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void ft_free(t_struct *s) {
    if (s->data) {
        free(s->data);
    }
    s->data = NULL;
    int i = 0;
    if (s->map) {
        while (s->map[i]) {
            free(s->map[i]);
            s->map[i] = NULL;
            i++;
        }
        free(s->map);
        s->map = NULL;
    }
    free(s);
    s = NULL;
}

void ft_init_struct(t_struct *s) {
    s->nLines = 0;
    s->nColumn = 0;
    s->empty = '\0';
    s->obstacle = '\0';
    s->full = '\0';
    s->data = NULL;
    s->map = NULL;
    s->area.xA = 0;
    s->area.yA = 0;
    s->area.xB = 0;
    s->area.yB = 0;
    s->area.square = 0;
}

int ft_strlen(char *str) {
    int i = 0;
    if (!str) {
        return 0;
    }
    while(str[i]) {
        i++;
    }
    return i;
}

char *ft_strdup(char *str) {
    int i = 0;
    char *dst = NULL;
    if (!str) {
        return (NULL);
    }
    dst = malloc(sizeof(char) * (ft_strlen(str) + 1));
    while (str[i]) {
        dst[i] = str[i];
        i++;
    }
    dst[i--] = '\0';
    if (dst[i] == '\n') {
        dst[i] = '\0';
    }
    return (dst);
}

int ft_pass_space(char *str, int i) {
    while ((str[i] >= 9 && str[i] <= 13) || str[i] == 32) {
        i++;
    }
    return (i);
}
