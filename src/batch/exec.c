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

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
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

/*
** p[0..1]: stdout pipe, p[2..3]: stderr pipe. stdin is /dev/null, so a
** program that reads it cannot steal the terminal.
*/
static void	child(int *p, const char *path, char **av)
{
	extern char	**environ;
	int			null;

	null = open("/dev/null", O_RDONLY);
	if (null >= 0)
		dup2(null, 0);
	dup2(p[1], 1);
	dup2(p[3], 2);
	close(p[0]);
	close(p[1]);
	close(p[2]);
	close(p[3]);
	if (null >= 0)
		close(null);
	execve(path, av, environ);
	_exit(127);
}

static int	open_pipes(int *p)
{
	if (pipe(p) < 0)
		return (0);
	if (pipe(p + 2) == 0)
		return (1);
	close(p[0]);
	close(p[1]);
	return (0);
}

static pid_t	start(const char *path, char **av, int *fds)
{
	int		p[4];
	pid_t	pid;

	if (!av || !open_pipes(p))
		return (-1);
	pid = fork();
	if (pid == 0)
		child(p, path, av);
	close(p[1]);
	close(p[3]);
	fds[0] = p[0];
	fds[1] = p[2];
	if (pid < 0)
	{
		close(p[0]);
		close(p[2]);
	}
	return (pid);
}

/*
** Runs path with the numbers as arguments (n >= 1). Its stdout goes to
** ex->text, its stderr to ex->err. Returns 0 when it could not be started.
*/
int	run_program(const char *path, const int *values, int n, t_exec *ex)
{
	char	**av;
	int		fds[2];
	pid_t	pid;

	memset(ex, 0, sizeof(*ex));
	av = build_argv(path, values, n);
	pid = start(path, av, fds);
	if (pid > 0)
		collect_output(pid, fds, ex);
	if (av)
		free(av[1]);
	free(av);
	return (pid > 0);
}
