#include <stdio.h>
#include <stdlib.h>

void	do_op(int n1, char *c, int n2)
{
	if (*c == '+')
		printf("%d", n1 + n2);
	else if (*c == '-')
		printf("%d", n1 - n2);
        else if (*c == '/')
		printf("%d", n1 / n2);
        else if (*c == '*')
		printf("%d", n1 * n2);
        else if (*c == '%')
		printf("%d", n1 % n2);

}


int	main(int argc, char **argv)
{
	if (argc == 4)
		do_op(atoi(argv[1]), argv[2], atoi(argv[3]));
	printf("\n");
	return (0);
}
