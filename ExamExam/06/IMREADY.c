#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/select.h>

int count = 0;
int max_fd = 0;
int ids[65536];
char *msgs[65536];
fd_set writed;
fd_set readed;
fd_set all_fd;
char buffer_r[1001];
char buffer_w[42];
int socketfd;

int extract_message(char **buf, char **msg)
{
	char	*newbuf;
	int	i;

	*msg = 0;
	if (*buf == 0)
		return (0);
	i = 0;
	while ((*buf)[i])
	{
		if ((*buf)[i] == '\n')
		{
			newbuf = calloc(1, sizeof(*newbuf) * (strlen(*buf + i + 1) + 1));
			if (newbuf == 0)
				return (-1);
			strcpy(newbuf, *buf + i + 1);
			*msg = *buf;
			(*msg)[i + 1] = 0;
			*buf = newbuf;
			return (1);
		}
		i++;
	}
	return (0);
}

char *str_join(char *buf, char *add)
{
	char	*newbuf;
	int		len;

	if (buf == 0)
		len = 0;
	else
		len = strlen(buf);
	newbuf = malloc(sizeof(*newbuf) * (len + strlen(add) + 1));
	if (newbuf == 0)
		return (0);
	newbuf[0] = 0;
	if (buf != 0)
		strcat(newbuf, buf);
	free(buf);
	strcat(newbuf, add);
	return (newbuf);
}

void fatal_error()
{
	write(2, "Fatal error\n", 12);
	exit(1);
}

void	broadcast(int from, char *str)
{
	for(int fd = 0; fd <= max_fd; fd++)
	{
		if( FD_ISSET(fd, &writed) && FD_ISSET(fd, &all_fd)
				&& fd != socketfd
				&& fd != from)
			send(fd, str, strlen(str), 0);
	}
}

void register_client(int fd)
{
	max_fd = fd > max_fd ? fd : max_fd;
	ids[fd] = count++;
	msgs[fd] = NULL;
	FD_SET(fd, &all_fd);
	sprintf(buffer_w, "server: client %d just arrived\n", ids[fd]);
	broadcast(fd, buffer_w);
}

void 	remove_client(int fd)
{
	sprintf(buffer_w, "server: client %d just left\n", ids[fd]);
	broadcast(fd, buffer_w);
	free(msgs[fd]);
	FD_CLR(fd, &all_fd);
	close(fd);
}

void	send_msg(int fd)
{
	char *msg;
	while(extract_message(&(msgs[fd]), &msg))
	{
		sprintf(buffer_w, "client %d: ", ids[fd]);
		broadcast(fd, buffer_w);
		broadcast(fd, msg);
		free(msg);
	}
}

int	create_socket()
{
	int fd = socket(AF_INET, SOCK_STREAM, 0);
	if (fd < 0)
		fatal_error();
	max_fd = fd;
	FD_SET(fd, &all_fd);
	return max_fd;
}

int main(int argc, char **argv) 
{
	if (argc != 2)
		write(2, "Wrong number arguments\n", 26), exit(1);
	FD_ZERO(&all_fd);
	socketfd = create_socket();

	struct sockaddr_in servaddr; 
 
	bzero(&servaddr, sizeof(servaddr)); 
	// assign IP, PORT 
	servaddr.sin_family = AF_INET; 
	servaddr.sin_addr.s_addr = htonl(2130706433); //127.0.0.1
	servaddr.sin_port = htons(atoi(argv[1])); 

	// Binding newly created socket to given IP and verification 
	if ((bind(socketfd, (const struct sockaddr *)&servaddr, sizeof(servaddr))) != 0 || listen(socketfd, 10) != 0) 
		fatal_error();
	while (1)
	{
		readed = writed = all_fd;
		if(select(max_fd + 1, &readed, &writed, NULL, NULL) < 0)
			fatal_error();
		for (int fd = 0; fd <= max_fd; fd++)
		{
			if (!FD_ISSET(fd, &readed))
				continue ;
			if (fd == socketfd)
			{
				socklen_t addr_len = sizeof(servaddr);
				int client_fd = accept(socketfd, (struct sockaddr *)&servaddr, &addr_len);
				if (client_fd >= 0)
					register_client(client_fd);
			}
			else
			{
				int read_bytes = recv(fd, buffer_r, 1000, 0);
				if (read_bytes <= 0)
					remove_client(fd);
				else
				{
					buffer_r[read_bytes] = '\0';
					msgs[fd] = str_join(msgs[fd], buffer_r);
					if (!msgs[fd])
						fatal_error();
					send_msg(fd);
				}
			}
		}
	}
	return 0;
}
