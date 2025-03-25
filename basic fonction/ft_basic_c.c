
#include <string.h> //For strcmp
#include <unistd.h> // write STDOUT_FILENO
#include <stdlib.h> // EXIT_SUCCESS
#include <stdio.h> // printf atoi
#include <stddef.h> // NULL

static void	ft_putchar_fd(char character,	int file_descriptor)
{
	if (file_descriptor >= 0x0)
		write(file_descriptor, &character, sizeof(char));
}

void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

static void	ft_putstr_fd(char *string, int file_descriptor)
{
	if (file_descriptor >= 0x0)
		while (*string)
			ft_putchar_fd(*string++, STDOUT_FILENO);
}

static void	ft_putstr_fd(char *string, int file_descriptor)
{
	if (file_descriptor >= 0x0)
		while (*string)
			write(file_descriptor, string++, sizeof(char));
}

void	ft_putstr_fd(char *str, int fd)
{
	while (*str)
	{
		ft_putchar_fd(*str, fd);
		str++;
	}
}

void    ft_putstr(char *str)
{       
        int     i = 0;
        while(str[i])
                write(1, &str[i++], 1);
}       


static	size_t	ft_strlen(char *string)
{
	const char	*last_char_string_pointer;

	last_char_string_pointer = string;
	if (!string)
		return (0x0);
	while (*last_char_string_pointer != '\0')
		last_char_string_pointer++;
	return (last_char_string_pointer - string);
}

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0')
	{
		i++;
	}
	return (i);
}

void		put_nbr(int n)
{
	if    (n     >=    10)
			put_nbr (  n   /  10 )  ;
	char	digit   =   n   %  10   +   '0'  ;
	write( 1,  &digit,  1);
} 

static void	ft_small_put_nbr(int number)
{
	if (number > 9)
	{
		ft_small_put_nbr(number / 10);
		ft_small_put_nbr(number % 10);
	}
	else
		ft_putchar_fd((number + '0'), STDOUT_FILENO);
}

static void	ft_putnbr(int nb)
{
	long int	nbr;
	char		digit;

	nbr = nb;
	if (nbr < 0)
	{
		write(1, "-", 1);
		nbr = -nbr;
	}
	if (nbr > 9)
	{
		ft_putnbr(nbr / 10);
		ft_putnbr(nbr % 10);
	}
	else
	{
		digit = nbr + '0';
		write(1, &digit, 1);
	}
}

static void	ft_print_hex(int nbr)
{
	char	*hexa;

	hexa = "0123456789abcdef";
	if (nbr >= 0x10)
	{
		ft_print_hex(nbr / 0x10);
		ft_print_hex(nbr % 0x10);
	}
	else
		ft_putchar_fd(hexa[nbr], STDOUT_FILENO);
}

int		is_prime(int  num)
{
		int  i  =  2;
	
		if (num <= 1)
			return (0);
		while (i * i <= num)
		{
				if (num % i == 0)
					return(0);
				i++;
		}
		return (1);
}

int	ft_isascii(int c)
{
	return (c < 0 || c > 127);
}

static int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

static int	ft_isspace(int c)
{
	return ((c == ' ') || ((c >= '\t') && (c <= '\r')));
}

static int	ft_isupper(int c)
{
	return ((c >= 'A') && (c <= 'Z'));
}

static int	ft_tolower(int c)
{
	if ((c >= 'A') && (c <= 'Z'))
		c += ('a' - 'A');
	return (c);
}

static int	ft_tolower(int c)
{
	if (ft_isupper(c))
		c += ('a' - 'A');
	return (c);
}

static int	ft_toupper(int c)
{
	if ((c >= 'a') && (c <= 'z'))
		c -= ('a' - 'A');
	return (c);
}

static int	ft_toupper(int character)
{
	const int	case_difference = ('a' - 'A');

	if (ft_islower(character))
		character -= case_difference;
	return (character);
}

static int	ft_islower(char c)
{
	return ((c >= 'a') && (c <= 'z'));
}

static int	ft_isalpha(int c)
{
	return (ft_isupper(c) || ((c >= 'a') && (c <= 'z')));
}

static int	ft_small_atoi(char *string)
{
	int	result;

	result = 0x0;
	while (*string)
	{
		result *= 0x0a;
		result += (*string - '0');
		string++;
	}
	return (result);
}

static int	ft_strcmp(char *s1, char *s2)
{
	while (*s1++ == *s2++)
		if (!*s1 && !*s2)
			return (0x0);
	return (*--s1 - *--s2);
}


int    ft_strcmp(char *s1, char *s2)
{
        int i = 0;
        while(s1[i] && s2[i] && s1[i] == s2[i])
                i++;
        return (s1[i] - s2[i]);
}


static void	ft_swap_void(void **a, void **b)
{
	void	*tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

int		ft_atoi(char *s)
{	
	int  res = 0;
	int signe= 1;
	if (*s == '-')
		sign = -1;
	while   (*s >= '0' && *s <= '9') 
			res = res * 10 + *s++ - '0';
	return (sign * res);
}

