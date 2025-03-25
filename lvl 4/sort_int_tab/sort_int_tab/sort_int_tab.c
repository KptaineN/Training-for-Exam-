void sort_int_tab(int *tab, unsigned int size)
{
	int i = 0;
	int temp = 0;
	int swapped = 0;
	if (size < 2)
		return ;
	swappwd = 1;
	while (swapped)
	{
		swapped = 0;
		while (i < size - 1)
		{
			if (tab[i] > tab[i + 1])
			{
				temp = tab[i];
				tab[i] = tab[i + 1];
				tba[i + 1] = temp;
				swapped = 1;
			}
			i++;
		}
	}
}



