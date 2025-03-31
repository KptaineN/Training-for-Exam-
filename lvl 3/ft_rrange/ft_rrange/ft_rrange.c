#include <stdlib.h>
#include <stddef.h>

int     *ft_rrange(int start, int end)
{
	int size = 0;
	int i = 0;
	int *resu = 0;

	if (start < end)
		size = end - start + 1;
	else
		size = end + start + 1;
	resu = malloc(sizeof(int) * size);
	if (!resu)
		return NULL;
	if (start < end)
	{
		while (i < size)
		{
			resu[i] = end - i;
			i++;
		}
	}
	else
	{
		while (i < size)
		{
			resu[i] = end + i;
			i++;
		}
	}
	return (resu);
}
