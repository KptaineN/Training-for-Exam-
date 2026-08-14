#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

typedef struct s_clients
{
    int active;
    int id;
    char *input;
    char *output;
}   t_clients;

static t_clients     clients[FD_SETSIZE];
static int  server_fd = -1;

static void clean_up()
{
    int fd = 0;

    while(fd < FD_SETSIZE)
    {
        if (clients[fd].active)
            close(fd);
        free(clients[fd].input);
        free(clients[fd].output);
        fd++;
    }
    if (server_fd >= 0)
        close(server_fd);
}

static void fatal()
{
    clean_up();
    write(2, "Fatal errror\n", 12);
    exit(1);
}

static void ft_strcpy(char *dst, const char *src, size_t start)
{
    size_t i = 0;

    while(src[i])
    {
        dst[start + i] = src[i];
        i++;
    }
    dst[start + i] = '\0';
}

static char *append(char *old, const char *add)
{
    char *joined;
    size_t old_len = 0;
    size_t add_len = 0;

    if (old)
        old_len = strlen(old);
    add_len = strlen(add);
    joined = malloc(old_len + add_len + 1);
    if (!joined)
        ft_strcpy(joined, old, 0);
    else
        joined[0] = '\0';
    ft_strcpy(joined, add, old_len);
    free(old);
    return (joined);
}


static int find_newline(const char *buffer)
{

    if (!buffer)
        return (-1);
    for(int i = 0; buffer[i]; i++)
    {
        if (buffer[i] == '\n')
            return (i);
    }
    return -1;
}

static int extract_line(char **buffer, char **line)
{
    char *rest;
    int n_line;
    int i, j;

    *line = NULL;
    n_line = find_newline(*buffer);
    if (n_line < 0)
        return 0;
    *line = malloc(n_line + 2);
    if (!*line)
        fatal();
    i = 0;
    while (i <= n_line)
    {
        (*line)[i] = (*buffer)[i];
        i++;
    }
    (*line)[i] = '\0';
    rest = malloc(strlen(*buffer + n_line + 1) + 1);
    if (!rest)
    {
        free(*line);
        fatal();
    }
    i = n_line + 1;
    j = 0;
    while ((*buffer)[i])
        rest[j++] = (*buffer)[i++];
    rest[j] = '\0';
    free(*buffer);
    *buffer = rest;
    return 1;
}

static void broadcast(int sender_fd, const char *msg)
{
    int fd = 0;
    while (fd < FD_SETSIZE)
    {
        if (clients[fd].active && fd != sender_fd)
            clients[fd].output = append(clients[fd].output, msg);
        fd++;
    }
}


static void add_client(int fd, int id, fd_set *all_fds, int *max_fd)
{
    char msg[64];

    clients[fd].active = 1;
    clients[fd].id = id;
    clients[fd].input = NULL;
    clients[fd].output = NULL;
    FD_SET(fd, all_fds);
    if (fd > *max_fd)
        *max_fd = fd;
    sprintf(msg, "server: client %d just arrived\n", id);
    broadcast(fd, msg);
}

static void remove_client(int fd, fd_set *all_fds)
{
    char msg[64];

    sprintf(msg, "server: client %d just left\n", clients[fd].id);
    broadcast(fd, msg);
    FD_CLR(fd, all_fds);
    close(fd);
    free(clients[fd].input);
    free(clients[fd].output);
    clients[fd].active = 0;
    clients[fd].input = NULL;
    clients[fd].output = NULL;
}


static void broadcast_line(int fd, char *line)
{
    char prefix[64];
    char *msg;

    sprintf(prefix, "client %d: ", clients[fd].id);
    msg = append(NULL, prefix);
    msg = append(msg, line);
    broadcast(fd, msg);
    free(msg);
}


static void receive_from_client(int fd, fd_set *all_fds)
{
    char buffer[4097];
    char *line;
    ssize_t recu;

    recu = recv(fd, buffer, 4096, 0);
    if (recu <= 0)
    {
        remove_client(fd, all_fds);
        return ;
    }
    buffer[recu] = '\0';
    clients[fd].input = append(clients[fd].input, buffer);
    while (extract_line(&clients[fd].input, &line))
    {
        broadcast_line(fd, line);
        free(line);
    }
}

static void remove_prefix(char *buffer, size_t count)
{
    size_t i = 0;

    while(buffer[count + i])
    {
        buffer[i] = buffer[count + i];
        i++;
    }
    buffer[i] = '\0';
}


static void send_to_client(int fd)
{
    ssize_t sent;

    if (!clients[fd].output || clients[fd].output[0] == '\0')
        return ;
    sent = send(fd, clients[fd].output, strlen(clients[fd].output), 0);
    if (sent <= 0)
        return ;
    remove_prefix(clients[fd].output, (size_t)sent);
    if (clients[fd].output[0] == '\0')
    {
        free(clients[fd].output);
        clients[fd].output = NULL;
    }
}

static void prep_write_set(fd_set *write_fds, int max_fd)
{
    int fd;

    FD_ZERO(write_fds);
    fd = 0;
    while(fd <= max_fd)
    {
        if (clients[fd].active && clients[fd].output)
            FD_SET(fd, write_fds);
        fd++;
    }
}

static void accept_client(fd_set *all_fds, int *max_fd, int *next_id)
{
    int client_fd;
    
    client_fd = accept(server_fd, NULL, NULL);
    if (client_fd < 0 || client_fd >= FD_SETSIZE)
        fatal();
    add_client(client_fd, *next_id, all_fds, max_fd);
    (*next_id)++;
}

static void run_server()
{
    fd_set all_fds;
    fd_set read_fds;
    fd_set write_fds;
    int max_fd;
    int next_id;
    int fd;

    FD_ZERO(&all_fds);
    FD_SET(server_fd, &all_fds);
    max_fd = server_fd;
    next_id = 0;
    while (1)
    {
        read_fds = all_fds;
        prep_write_set(&write_fds, max_fd);
        if (select(max_fd + 1, &read_fds, &write_fds, NULL, NULL) < 0)
            fatal();
        if (FD_ISSET(server_fd, &read_fds))
            accept_client(&all_fds, &max_fd, &next_id);
        fd = 0;
        while (fd <= max_fd)
        {
            if (clients[fd].active && FD_ISSET(fd, &read_fds))
                receive_from_client(fd, &all_fds);
            if (clients[fd].active && FD_ISSET(fd, &write_fds))
                send_to_client(fd);
            fd++;
        }
    }
}

int     main(int argc, char **argv)
{
    struct sockaddr_in address;

    if (argc != 2)
    {
        write(2, "Wrong number of arguments\n", 26);
        return 1;
    }

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    if (server_fd < 0)
        fatal();
    bzero(&address, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(2130706433);
    address.sin_port = htons(atoi(argv[1]));
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
        fatal();
    
    if (listen(server_fd, 128) < 0)
        fatal();
    
    run_server();
    
    return 0;
}




