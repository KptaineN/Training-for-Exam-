#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int ft_popen(const char *file, char *const argv[], char type)
{
    if (!file || !argv || (type != 'r' || type != 'w'))
        return (1);
    int fd[2];
    if (pipe(fd) == -1)
        return (-1);
    const pid_t pid = fork();
    printf ("PID :%ld -- PPID :  %ld\n", (long) getpid(), (long) getpid());
    
    if (pid == -1)
    {
        close(fd[0]);
        close(fd[1]);
        return (-1);
    }

    if (type == 'r')
    {
        if (pid == 0)
        {
            if (dup2(1, 1) == -1)
                exit(-1);
            close(fd[0]);
            close(fd[1]);
            execvp(file, argv);
            exit(-1);
        }
        close(fd[1]);
        return (fd[0]);
    }
    else
    {
        if (pid == 0)
        {
            if (dup2(0, 0) == -1)
                exit(-1);
            close(fd[0]);
            close(fd[1]);
            execvp(file, argv);
            exit(-1);
        }
        close(fd[0]);
        return (fd[1]);
    }
}
// main.c
#include <stdio.h>
#include <unistd.h>   // read, write, close
#include <string.h>   // strlen
#include <errno.h>


static void print_fd(int fd)
{
    char buf[256];
    ssize_t n;

    while ((n = read(fd, buf, sizeof(buf))) > 0)
        write(STDOUT_FILENO, buf, n);
}

int main(void)
{
    int  fd;
    char *argv_ls[] = {"ls", "-1", NULL};

    printf("=== TEST 1 : type 'r' avec ls ===\n");
    fd = ft_popen("ls", (char *const *)argv_ls, 'r');
    if (fd == -1)
    {
        perror("ft_popen(ls, 'r')");
    }
    else
    {
        print_fd(fd);
        close(fd);
    }

    printf("\n\n=== TEST 2 : type 'w' avec cat ===\n");
    // On envoie du texte à 'cat', qui va juste le réécrire sur stdout
    char *argv_cat[] = {"cat", NULL};
    fd = ft_popen("cat", (char *const *)argv_cat, 'w');
    if (fd == -1)
    {
        perror("ft_popen(cat, 'w')");
    }
    else
    {
        const char *msg = "HELLO FROM ft_popen (mode 'w')\nDeuxième ligne.\n";
        write(fd, msg, strlen(msg));
        close(fd); // important : dire à cat qu'on a fini d'écrire
    }

    printf("\n\n=== TEST 3 : type invalide ===\n");
    fd = ft_popen("ls", (char *const *)argv_ls, 'x');
    printf("ft_popen(ls, 'x') doit retourner -1 -> %d\n", fd);

    printf("\n=== TEST 4 : commande inconnue (comportement attendu) ===\n");
    char *argv_bad[] = {"commande_qui_n_existe_pas", NULL};
    fd = ft_popen("commande_qui_n_existe_pas", (char *const *)argv_bad, 'r');
    printf("ft_popen(cmd_inexistante, 'r') retourne -> %d\n", fd);
    if (fd != -1)
    {
        // En pratique il n'y aura probablement rien à lire
        print_fd(fd);
        close(fd);
    }

    printf("\n=== TESTS TERMINÉS ===\n");
    return 0;
}

