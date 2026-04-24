#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int	main(int argc, char **argv)
{
	if (argc != 3)
		return (1);

	int n1 = atoi(argv[1]);
	int n2 = atoi(argv[2]);

	double result = sqrt((double)n1) * n2;

	printf("%.2f\n", result);
	return (0);
}
