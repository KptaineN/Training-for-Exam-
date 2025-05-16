#include <stdlib.h>

int     *ft_range(int start, int end)
{
	int size = (end - start) + 1;
	int *arr;
	int i = 0;

	if (start <= end)
		size = (end - start) + 1;
	else
		size = (start - end) + 1;
	arr = malloc(sizeof(int) * size);	
	if (start <= end)
	{
		while (i < size)
		{
			arr[i] = start + i;	
			i++;
		}
	}
	else
	{
		while (i < size)
		{
			arr[i] = start - i;
			i++;
		}
	}
	return (arr);
}
