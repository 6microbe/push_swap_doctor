/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>
#include "ps_doctor.h"

static char	**build_argv(const char *path, const int *values, int n)
{
	char	**av;
	char	*text;
	int		i;

	av = malloc(sizeof(char *) * (n + 2));
	text = malloc(12 * (n + 1));
	if (!av || !text)
	{
		free(av);
		free(text);
		return (NULL);
	}
	av[0] = (char *)path;
	i = -1;
	while (++i < n)
	{
		av[i + 1] = text + 12 * i;
		snprintf(av[i + 1], 12, "%d", values[i]);
	}
	av[n + 1] = NULL;
	return (av);
}

static void	child(int fd[2], const char *path, char **av)
{
	extern char	**environ;

	dup2(fd[1], 1);
	dup2(fd[1], 2);
	close(fd[0]);
	close(fd[1]);
	execve(path, av, environ);
	_exit(127);
}

static void	collect(pid_t pid, int fd, t_exec *ex)
{
	int	status;

	ex->text = read_output(fd, &ex->timed_out);
	if (ex->timed_out)
		kill(pid, SIGKILL);
	close(fd);
	waitpid(pid, &status, 0);
	ex->exit_code = 0;
	ex->signal = 0;
	if (WIFEXITED(status))
		ex->exit_code = WEXITSTATUS(status);
	if (WIFSIGNALED(status) && !ex->timed_out)
		ex->signal = WTERMSIG(status);
}

/*
** Runs path with the numbers as arguments (n >= 1); stdout and stderr go
** to ex->text. Returns 0 when the program could not be started at all.
*/
int	run_program(const char *path, const int *values, int n, t_exec *ex)
{
	char	**av;
	int		fd[2];
	pid_t	pid;

	memset(ex, 0, sizeof(*ex));
	av = build_argv(path, values, n);
	if (!av)
		return (0);
	if (pipe(fd) < 0)
	{
		free(av[1]);
		free(av);
		return (0);
	}
	pid = fork();
	if (pid == 0)
		child(fd, path, av);
	close(fd[1]);
	if (pid > 0)
		collect(pid, fd[0], ex);
	else
		close(fd[0]);
	free(av[1]);
	free(av);
	return (pid > 0);
}
