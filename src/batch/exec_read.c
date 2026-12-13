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
#include <sys/wait.h>
#include "ps_doctor.h"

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
** Waits at most 100 ms for output. Returns 1 when there is some, 0 to wait
** again, -1 when time is up, -2 when push_swap has ended but its output is
** still open (a child it started keeps it): what it printed is all there is.
*/
static int	poll_slice(struct pollfd *p, long end, pid_t pid)
{
	siginfo_t	info;
	long		left;

	left = end - now_ms();
	if (left <= 0)
		return (-1);
	if (left > 100)
		left = 100;
	if (poll(p, 2, left) > 0)
		return (1);
	memset(&info, 0, sizeof(info));
	if (waitid(P_PID, pid, &info, WEXITED | WNOHANG | WNOWAIT) == 0
		&& info.si_pid == pid)
		return (-2);
	return (0);
}

/*
** Reads stdout and stderr until both are closed. Returns 0 on timeout.
*/
static int	read_both(int *fds, t_ops *bufs, long end, pid_t pid)
{
	struct pollfd	p[2];
	int				i;
	int				r;

	memset(p, 0, sizeof(p));
	p[0].fd = fds[0];
	p[1].fd = fds[1];
	p[0].events = POLLIN;
	p[1].events = POLLIN;
	while ((p[0].fd >= 0 || p[1].fd >= 0) && bufs[0].count < MAX_OUTPUT)
	{
		r = poll_slice(p, end, pid);
		if (r < 0)
			return (r == -2);
		i = -1;
		while (r && ++i < 2)
			if (p[i].fd >= 0 && p[i].revents && !read_once(p[i].fd, &bufs[i]))
				p[i].fd = -1;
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
	ex->timed_out = !read_both(fds, bufs, end, pid);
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
