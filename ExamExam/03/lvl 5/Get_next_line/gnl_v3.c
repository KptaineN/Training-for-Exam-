#include ‘get_next_line.h’
#include <fcntl.h>
#include <stdio.h>

#include "get_next_line.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int	ft_getc(int fd)
{
	static t_buffer	buf;

	if (buf.n == 0)
	{
		buf.n = read(fd, buf.buf, BUFFER_SIZE);
		if (buf.n < 0)
		{
			buf.n = 0;
			return (READ_ERROR);
		}
		buf.bufp = buf.buf;
	}
	if (--buf.n >= 0)
	{
		return ((unsigned char)*buf.bufp++);
	}
	buf.n = 0;
	return (EOF);
}

static int	ft_putc(t_string *str, char c)
{
	size_t	i;
	char	*tmp;

	if (str->len + 1 > str->capa)
	{
		tmp = str->str;
		str->str = (char *)malloc((str->capa + BLOCK_SIZE) * sizeof(char));
		if (!str->str)
		{
			free(tmp);
			return (1);
		}
		i = 0;
		while (i < str->len)
		{
			str->str[i] = tmp[i];
			i++;
		}
		free(tmp);
		str->capa += BLOCK_SIZE;
	}
	str->str[str->len] = c;
	str->len++;
	return (0);
}

int main(void) {
    int fd;
    int c;.

    fd = open(‘test.txt’, O_RDONLY);
    while (1) {
        c = ft_getc(fd);
        if (c == EOF)
            break ;
        printf(‘%c’, c);
    }
    close(fd);
    return (0);
}

char *get_next_line(int fd) {
    // Using t_string str instead of t_string *str makes implementation easier
    // since there is no need to malloc and free the structure.
    t_string str;
    char c;

    // initialization
    str.str = NULL;
    str.len = 0;
    str.capa = 0;

    while(1) // infinite loop
    {  
        c = ft_getc(fd); // read one character
        if (c == READ_ERROR)
	{
		free(str.str);
	        return (NULL);
	}
        if(c == EOF) 
            break;  // exit loop if end of file
        ft_putc(&str, c);   // put in one character
        if(c == '\n') 
            break;  // exit loop if newline
    }
    if(str.len > 0) {
        if ft_putc(&str, '\0');    // put in NULL character at the end
              return NULL;
   }
    return str.str;
}
