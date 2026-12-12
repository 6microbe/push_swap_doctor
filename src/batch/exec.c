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
** Runs av[0]-style program `path` with the arguments av (av[0] included),
** stdin from /dev/null. Returns 0 when it could not be started.
*/
int	run_args(const char *path, char **av, t_exec *ex)
{
	int		fds[2];
	pid_t	pid;

	memset(ex, 0, sizeof(*ex));
	pid = start(path, av, fds);
	if (pid > 0)
		collect_output(pid, fds, ex);
	return (pid > 0);
}

/*
** Runs push_swap with the numbers as separate arguments.
*/
int	run_program(const char *path, const int *values, int n, t_exec *ex)
{
	char	**av;
	int		ok;

	memset(ex, 0, sizeof(*ex));
	av = build_argv(path, values, n);
	if (!av)
		return (0);
	ok = run_args(path, av, ex);
	free(av[1]);
	free(av);
	return (ok);
}
