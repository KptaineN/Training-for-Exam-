#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

/* Redirections dans le fils : stdin depuis prev_fd, stdout vers pipe si besoin */
static int	setup_child_io(int prev_fd, int has_next, int pipefd[2])
{
	if (prev_fd != -1)
	{
		if (dup2(prev_fd, STDIN_FILENO) == -1)
			return (-1);
		close(prev_fd);
	}
	if (has_next)
	{
		close(pipefd[0]);
		if (dup2(pipefd[1], STDOUT_FILENO) == -1)
			return (-1);
		close(pipefd[1]);
	}
	return (0);
}

/* Gestion des fd dans le parent après le fork (comme dans ton code original) */
static void	parent_update_io(int *prev_fd, int has_next, int pipefd[2])
{
	if (*prev_fd != -1)
		close(*prev_fd);
	if (has_next)
	{
		close(pipefd[1]);
		*prev_fd = pipefd[0];
	}
	else
		*prev_fd = -1;
}

/* Attendre tous les enfants et renvoyer 0 si tout OK, 1 si un enfant != 0 */
static int	wait_for_children(void)
{
	int	status;
	int	exit_code;

	exit_code = 0;
	while (wait(&status) != -1)
	{
		if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
			exit_code = 1;
	}
	return (exit_code);
}

int	picoshell(char **cmds[])
{
	pid_t	pid;
	int		pipefd[2];
	int		prev_fd;
	int		i;
	int		has_next;

	prev_fd = -1;
	i = 0;
	while (cmds[i])
	{
		has_next = (cmds[i + 1] != NULL);
		if (has_next && pipe(pipefd) == -1)
			return (1);
		pid = fork();
		if (pid == -1)
		{
			if (has_next)
			{
				close(pipefd[0]);
				close(pipefd[1]);
			}
			return (1);
		}
		if (pid == 0)
		{
			if (setup_child_io(prev_fd, has_next, pipefd) == -1)
				exit(1);
			execvp(cmds[i][0], cmds[i]);
			/* Si execvp échoue */
			exit(1);
		}
		parent_update_io(&prev_fd, has_next, pipefd);
		i++;
	}
	return (wait_for_children());
}

