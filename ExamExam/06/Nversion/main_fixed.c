#include "micro_serv.h"

void fatal(void)
{
    write(2, "Fatal error\n", 12);
    exit(1);
}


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

void append(char **buf, char *text)
{
    char *joined = str_join(*buf, text);

    if (joined == NULL)
        fatal();
    *buf = joined;
}

void broadcast(t_server *s, int sender, char *text)
{
    int fd = 0;

    while (fd <= s->max_fd)
    {
        if (FD_ISSET(fd, &s->active) && fd != sender && fd != s->server_fd)
            append(&s->c[fd].output, text);
        fd++;
    }
}

void announce(t_server *s, int fd, char *event)
{
    char text[80];

    sprintf(text, "server: client %d just %s\n", s->c[fd].id, event);
    broadcast(s, fd, text);
}

void disconnect_client(t_server *s, int fd)
{
    announce(s, fd, "left");
    FD_CLR(fd, &s->active);
    close(fd);
    free(s->c[fd].input);
    free(s->c[fd].output);
    memset(&s->c[fd], 0, sizeof(s->c[fd]));
    while (s->max_fd > s->server_fd && !FD_ISSET(s->max_fd, &s->active))
        s->max_fd--;
}

void receive_client(t_server *s, int fd)
{
    char    chunk[4097];
    char    prefix[64];
    ssize_t n;
    int     result;
    char    *message = NULL;

    n = recv(fd, chunk, sizeof(chunk) - 1, MSG_DONTWAIT);
    if (n < 0)
        return;
    if (n == 0)
    {
        disconnect_client(s, fd);
        return;
    }
    chunk[n] = '\0';
    append(&s->c[fd].input, chunk);
    sprintf(prefix, "client %d: ", s->c[fd].id);
    while ((result = extract_message(&s->c[fd].input, &message)) == 1)
    {
        broadcast(s, fd, prefix);
        broadcast(s, fd, message);
        free(message);
        message = NULL;
    }
    if (result < 0)
        fatal();
}

void send_client(t_server *s, int fd)
{
    t_client *c;
    ssize_t sent;

    c = &s->c[fd];
    if (!c->output)
        return;
    size_t size_sent = strlen(c->output) - c->osend;
    char *buffer = c->output + c->osend;
    sent = send(fd, buffer, size_sent, MSG_NOSIGNAL);
    if (sent <= 0)
        return;
    c->osend += sent;
    if (c->osend == strlen(c->output))
    {
        free(c->output);
        c->output = NULL;
        c->osend = 0;
    }
}

void accept_client(t_server *s)
{
    int fd = accept(s->server_fd, NULL, NULL);

    if (fd < 0)
        return;
    if (fd >= FD_SETSIZE)
    {
        close(fd);
        return;
    }
    s->c[fd].id = s->next_id++;
    FD_SET(fd, &s->active);
    if (fd > s->max_fd)
        s->max_fd = fd;
    announce(s, fd, "arrived");
}

void    run_serv(t_server *s)
{
    fd_set  reads;
    fd_set  writes;
    int fd = 0;

    while (1)
    {
        reads = s->active;
        FD_SET(s->server_fd, &reads);
        FD_ZERO(&writes);
        fd = -1;
        while(++fd <= s->max_fd)
        {
            if (FD_ISSET(fd, &s->active) 
                    && fd != s->server_fd
                    && s->c[fd].output != NULL)
                FD_SET(fd, &writes);
        }
        if (select(s->max_fd + 1, &reads, &writes, NULL, NULL) < 0)
            fatal();
        fd = -1;
        while(++fd <= s->max_fd)
        {
            if (fd != s->server_fd
                    && FD_ISSET(fd, &s->active)
                    && FD_ISSET(fd, &reads))
                receive_client(s, fd);
            if (fd != s->server_fd
                    &&FD_ISSET(fd, &s->active) 
                    && FD_ISSET(fd, &writes))
                send_client(s, fd);
        }
        if (FD_ISSET(s->server_fd, &reads))
            accept_client(s);
    }
    
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        return (write(2, "Wrong number of arguments\n", 26) ,1);
    }
	int sockfd;
	struct sockaddr_in servaddr; 

	// socket create and verification 
	sockfd = socket(AF_INET, SOCK_STREAM, 0); 
	if (sockfd == -1) { 
		printf("socket creation failed...\n"); 
		exit(0); 
	} 
 
	bzero(&servaddr, sizeof(servaddr)); 

	// assign IP, PORT 
	servaddr.sin_family = AF_INET; 
	servaddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); //127.0.0.1
	servaddr.sin_port = htons(atoi(argv[1])); 

	// Binding newly created socket to given IP and verification 
	if ((bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr))) != 0 || listen(sockfd, 128) != 0)  
		fatal();
    
    t_server serv;
    bzero(&serv, sizeof(serv));
    FD_ZERO(&serv.active);
    serv.server_fd = sockfd;
    FD_SET(serv.server_fd, &serv.active);
    serv.max_fd = sockfd;
    run_serv(&serv);
	
    return 0;
}
