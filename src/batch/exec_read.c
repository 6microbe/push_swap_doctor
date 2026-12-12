/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_read.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <poll.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>
#include "ps_doctor.h"

static long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000);
}

/*
** Returns 1 while there is more to read, 0 at the end of the stream.
*/
static int	read_once(int fd, t_ops *buf)
{
	char	chunk[4096];
	ssize_t	got;

	got = read(fd, chunk, sizeof(chunk));
	return (got > 0 && append(buf, chunk, got));
}

/*
** Reads stdout and stderr until both are closed. Returns 0 on timeout.
*/
static int	read_both(int *fds, t_ops *bufs, long end)
{
	struct pollfd	p[2];
	int				left;
	int				i;

	memset(p, 0, sizeof(p));
	p[0].fd = fds[0];
	p[1].fd = fds[1];
	p[0].events = POLLIN;
	p[1].events = POLLIN;
	left = 2;
	while (left > 0 && bufs[0].count < MAX_OUTPUT)
	{
		if (now_ms() >= end || poll(p, 2, end - now_ms()) <= 0)
			return (0);
		i = -1;
		while (++i < 2)
		{
			if (p[i].fd >= 0 && p[i].revents && !read_once(p[i].fd, &bufs[i]))
			{
				p[i].fd = -1;
				left--;
			}
		}
	}
	return (1);
}

/*
** Waits for the end of the program, even if it closed its output early.
** Returns 0 if it had to be killed.
*/
static int	wait_child(pid_t pid, long end, int *status)
{
	while (waitpid(pid, status, WNOHANG) == 0)
	{
		if (now_ms() >= end)
		{
			kill(pid, SIGKILL);
			waitpid(pid, status, 0);
			return (0);
		}
		usleep(1000);
	}
	return (1);
}

void	collect_output(pid_t pid, int *fds, t_exec *ex)
{
	t_ops	bufs[2];
	long	end;
	int		status;

	memset(bufs, 0, sizeof(bufs));
	status = 0;
	end = now_ms() + timeout_s() * 1000L;
	ex->timed_out = !read_both(fds, bufs, end);
	ex->too_big = bufs[0].count >= MAX_OUTPUT;
	if (ex->timed_out || ex->too_big)
		kill(pid, SIGKILL);
	if (!wait_child(pid, end, &status))
		ex->timed_out = 1;
	close(fds[0]);
	close(fds[1]);
	mark_nul(bufs[0].op, bufs[0].count);
	ex->text = buf_text(&bufs[0]);
	ex->err = buf_text(&bufs[1]);
	if (WIFEXITED(status))
		ex->exit_code = WEXITSTATUS(status);
	if (WIFSIGNALED(status) && !ex->timed_out)
		ex->signal = WTERMSIG(status);
}
