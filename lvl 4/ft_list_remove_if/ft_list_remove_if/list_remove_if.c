#include "ft_list.h"
#include <stdlib.h>

void ft_list_remove_if(t_list **begin_list, void *data_ref, int (*cmp)())
{
	t_list **current = begin_list;
	t_list *temp;

	while (*current)
	{
		if (cmp((*current)->data, data_ref) == 0)
		{
			temp = *current;
			*current = (*curent)->next;
			free(temp);
		}
		else
		{
			current = &(*current)->next;
		}
	}
}
