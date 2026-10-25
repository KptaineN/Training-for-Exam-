  #include <errno.h>
  #include <string.h>
  #include <unistd.h>
  #include <stdlib.h>
  #include <stdio.h>
  #include <netdb.h>
  #include <sys/socket.h>
  #include <netinet/in.h>

typedef struct  s_client
{
    int id;
    char *input;
    char *output;
    size_t  osend;
}   t_client;

typedef struct s_server
{
    t_client c[FD_SETSIZE];
    fd_set  active;
    int server_fd;
    int max_fd;
    int next_id;
    char *msg;
}   t_server;


void fatal(void);
