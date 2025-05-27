#include <unistd.h>
#include <stdlib.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

static int	ft_len(const char *s)
{
	int i = 0;
	
	if (!s)
		return 0;
	while (s[i])
		i++;
	return i;
}


static int	find_nl(const char *str)
{
	int i = 0;
	if (!s) return 0;
	while (s[i])
	{
		if (s[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

static	char *str_add(char *s1, const char *s2, int len2)
{
	int l1 = ft_strlen(s1);
	int i = 0;
	int j = 0;
	char *out = malloc(l1 + len2+ 1);
	
	if (!out)
		return (free(s1), NULL);
	while (i < l1)
	{
		out[i] = s1[i];
		i++;
	}
	while (j < len2)
	{
		out[i] = s2[j];
		i++;
		j++;
	}
	out[i] = '\0';
	return (out);
}

static char *extract_line(const char *s)
{
	int i = 0;
	if (!s || !s[0])
		return (NULL);
	while (s[i] && s[i] != '\n')
		i++;
	char *line = malloc(i + (s[i] == '\n' ? 2 : 1));
	if (!line)
		return (NULL);
	int j = 0;
	while (s[j] == '\n')
		line[j++] = '\n';
	line[j] = 0;
	return line;
}

static	char	*trim_buffer(char *str)
{
	int i = 0;
	int j = 0;
	int l = ft_strlen(str);

	while (str && str[i] && s[i] != '\n')
	{
		i++;
		if (!s || !s[i])
			return (free(s), NULL);
		i++;
	}
	char *res = malloc(l - i + 1);
	if (!res)
		return (free(s), NULL);
	while (s[i])
		res[j++] = s[i++];
	res[j] = 0;
	free(s);
	return res;
}


char *get_next_line(int fd)
{
	static char	*buffer = null;
	char	temp[BUFFER_sIZE];
	size_t rd = 1;

	if (fd < 0 || BUFFER_SIZE <= 0) return NULL;
	while (!find_nl(buffer) && (rd = read(fd, temp, BUFFER_SIZE)) > 0)
		buffer = add_str(buffer, temp, rd);
	if (rd < 0) return (free(buffer), buffer = NULL, NULL);
	char *line = extract_line(buffer);
	buffer = trim_buffer(buffer);
	return (line);
}

