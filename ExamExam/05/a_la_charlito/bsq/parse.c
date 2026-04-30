/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chboegne <chboegne@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 14:14:46 by chboegne          #+#    #+#             */
/*   Updated: 2026/04/30 14:34:29 by chboegne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

bool ft_save_file_in_struct(t_struct *s, char *file) {
    int i = 0;
    char *line = NULL;
    size_t len = 0;
    FILE *fp = fopen(file, "r");
    ssize_t read = getline(&line, &len, fp);
    while ((read = getline(&line, &len, fp)) > 0) {
        i++;
    }
    free(line);
    fclose (fp);
    if (i == 0) {
        return (false);
    }
    ////////////////////////////////////////////////////
    s->map = malloc(sizeof(char *) * (i + 1));
    if (!s->map) {
        return (false);
    }
    i = 0;
    line = NULL;
    len = 0;
    fp = fopen(file, "r");
    read = getline(&line, &len, fp);
    s->data = ft_strdup(line);
    while ((read = getline(&line, &len, fp)) > 0) {
        s->map[i] = ft_strdup(line);
        if (!s->map[i]) {
            return (false);
        }
        i++;
    }
    s->map[i] = NULL;
    free(line);
    fclose (fp);
    return (true);
}

bool ft_save_data(t_struct *s) {
    int i = 0;
    i = ft_pass_space(s->data, i);
    while (s->data[i] >= '0' && s->data[i] <= '9') {
        s->nLines = s->nLines * 10 + s->data[i++] - '0';
    }
    i = ft_pass_space(s->data, i);
    if (s->data[i]) {
        s->empty = s->data[i++];
    }
    i = ft_pass_space(s->data, i);
    if (s->data[i]) {
        s->obstacle = s->data[i++];
    }
    i = ft_pass_space(s->data, i);
    if (s->data[i]) {
        s->full = s->data[i++];
    }
    i = ft_pass_space(s->data, i);
    if (!s->empty || !s->obstacle || !s->full || s->data[i] != '\0') {
        return (false);
    }
    return (true);
}

bool ft_parse_data(t_struct *s) {
    int i = 0;
    while (s->data[i] >= 32 && s->data[i] <= 126) {
        i++;
    }
    if (s->data[i] != '\0') {
        return (false);
    }
    i = 0;
    int j;
    while (s->map[i]) {
        j = 0;
        while (s->map[i][j] && (s->map[i][j] == s->empty || s->map[i][j] == s->obstacle || s->map[i][j] == s->full)) {
            j++;
        }
        if (s->map[i][j] != '\0' || (i > 0 && j != ft_strlen(s->map[i - 1]))) {
            return (false);
        }
        i++;
    }
    if (i != s->nLines) {
        return (false);
    }
    s->nColumn = j;
    return (true);
}
