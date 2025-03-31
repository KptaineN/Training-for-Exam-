#include <stdlib.h>

int     *ft_rrange(int start, int end)
{       
        int i = 0;
        int size = end - start + 1;
        int *arr = malloc(sizeof(int) * size);
        
        while (i < size)
        {       
                arr[i] = start + i;
                i++;
        }       
        return (arr)
} 
