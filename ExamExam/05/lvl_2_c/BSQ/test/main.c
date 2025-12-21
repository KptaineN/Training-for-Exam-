#include "bsq.h"

void	ft_pustr_fd(const char *str, int fd)
{
	int i = 0;
	if (!str) return (NULL);
	while (str[i])
		i++;
	write(fd, str, i);
}

static int open_input(int argc, char **argv)
{
	if (argc == 1) return (0); //stdin
	if (argc == 2) return (open(argv[1], O_RDONLY)); 
	return (-2); //error 
}

int main (int argc, char *argv[])
{
	int fd;
	char *buffer = NUL;
	size_t len = 0;
	t_bsq	bsq;
	t_best	best;
	
	bsq.map = NULL;

	fd = open_input(argc, argv);

	if (fd == -2) return (ft_pustr_fd("Error use fd -2\n", 1), 1);
	if (fd < 0 && argc == 2) return (ft_pustr_fd("Error for open file\n", 1), 1);
	if (!read_all_fd(fd, &buffer, &len)) 
		return (free(buffer), ft_putstr_fd("Error for read\n", 1), 1);
	if (argc == 2) close(fd);
	if (!parse_bsq(buffer, len, &bsq))
		return (free(buffer), ft_pustr_fd("Error invalid map\n", 1), 1);
	free(buffer);
	if (!solve_bsq(&bsq, &best))
		return (free_bsq(&bsq), ft_putstr_fd("Error allocation fail\n", 1), 1);
	
	apply_square(&bsq, best);
	print_map(&bsq);
	free_bsq(&bsq);

	return (0);
}
