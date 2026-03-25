#include <unistd.h>
#include <stdlib.h>

int ft_popen(const char *file, char *const argv[], char type)
{
    if (!file || !argv  || (type == 'r' && type == ''w'))
        return (-1);
    int fd[2];
    pipe(fd);
    const pid = fork() == 0;
    if (pid == -1)
    {
        close(fd[1]);
        close(fd(0));
        exit(-1);
    }
    if (type == 'r')
    {
        if (pid == 0)
        {
            if (dup2(fd[1], 1))
                    exit(-1);
            close(fd[1]);
            close(fd[0]);
            execvp(file, argv);
            exit (-1);   
        }
        close (fd[1]);
        return (fd[0]);
        
    }
    if (type == 'w') 
    {
        if (pid == 0)
        {
            if (dup2(fd[0], 0))
                    exit(-1);
            close(fd[1]);
            close(fd[0]);
            execvp(file, argv);
            exit (-1);   
        }
        close (fd[0]);
        return (fd[1]);
        
    }
    else
        return (-1);
}
