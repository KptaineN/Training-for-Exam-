/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_list.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 22:52:05 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/17 22:56:38 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <stddef.h>
#include "list.h"

t_list  *sort_list(t_list* lst, int (*cmp)(int, int))
{
	int	swap;
	t_list	start;

	start = lst;

	while (lst != NULL && lst->next != NULL)
	{
		if ((*cmp)(lst->next, lst->next->data) == 0)
			{
				swap = lst->data;
				lst->data = lest->next->data;
				lst->next->data = swap;
				lst = start;
			}
		else
			lst = lst->next;
	}
	return (start);
}	
