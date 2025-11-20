// Write your C code here

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int ft_popen(const char *file, char *const argv[], char type)
{
    if (!file || !argv || (type == 'r' && type == 'w'))
        return (-1);
    int fd[2];
    pipe(fd);
    if (type == 'r')
    {
        if (fork() == 0)
        {
            dup2(fd[1], STDOUT_FILENO);
            close(fd[0]);
            close(fd[1]);
            execvp(file, argv);
            exit(-1);
        }
        close(fd[1]);
        return (fd[0]);
    }
    if (type == 'w')
    {
        if (fork() == 0)
        {
            dup2(fd[0], STDIN_FILENO);
            close(fd[1]);
            close(fd[0]);
            execvp(file, argv);
            exit(-1);
        }
        close(fd[0]);
        return (fd[1]);
    }
    return (-1);
}

/* Utilitaire minimal si tu n'as pas GNL */
char *simple_readline(int fd)
{
    char *buf = malloc(1024);
    int i = 0;
    char c;

    while (read(fd, &c, 1) == 1)
    {
        buf[i++] = c;
        if (c == '\n')
            break;
    }
    buf[i] = 0;
    if (i == 0) { free(buf); return NULL; }
    return buf;
}

int main(void)
{
    int   fd;
    char *line;

    printf("=== TEST 1 : type 'r' avec ls ===\n");
    fd = ft_popen("ls", (char *const[]){"ls", NULL}, 'r');
    if (fd == -1)
        return (printf("ERREUR: ft_popen(ls,'r') = -1\n"), 1);

    while ((line = simple_readline(fd)))
    {
        printf(">> %s", line);
        free(line);
    }
    close(fd);



    printf("\n=== TEST 2 : type 'w' avec cat ===\n");
    fd = ft_popen("cat", (char *const[]){"cat", NULL}, 'w');
    if (fd == -1)
        return (printf("ERREUR: ft_popen(cat,'w') = -1\n"), 1);

    write(fd, "HELLO FROM POPEN\n", 18);
    write(fd, "DEUXIEME LIGNE\n", 16);
    close(fd); // indispensable sinon cat attend encore des données



    printf("\n=== TEST 3 : type invalide ===\n");
    fd = ft_popen("ls", (char *const[]){"ls", NULL}, 'x');
    printf("ft_popen(ls,'x') doit retourner -1 -> %d\n", fd);



    printf("\n=== TEST 4 : commande inconnue ===\n");
    fd = ft_popen("commandepaspossible", (char *const[]){"commandepaspossible", NULL}, 'r');
    printf("ft_popen(cmd_inexistante,'r') -> %d\n", fd);

    return 0;
}
