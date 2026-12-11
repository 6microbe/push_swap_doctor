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
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include "ps_doctor.h"

static long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000);
}

/*
** Reads the child output until EOF. Gives up after TIMEOUT_MS in total.
*/
char	*read_output(int fd, int *timed_out)
{
	struct pollfd	pfd;
	t_ops			buf;
	char			chunk[4096];
	long			end;
	ssize_t			got;

	memset(&buf, 0, sizeof(buf));
	pfd.fd = fd;
	pfd.events = POLLIN;
	end = now_ms() + TIMEOUT_MS;
	got = 1;
	while (got > 0 && !*timed_out)
	{
		*timed_out = now_ms() >= end || poll(&pfd, 1, end - now_ms()) == 0;
		got = 0;
		if (!*timed_out)
			got = read(fd, chunk, sizeof(chunk));
		if (got > 0 && !append(&buf, chunk, got))
			got = -1;
	}
	if (!append(&buf, "", 1))
		return (NULL);
	return (buf.op);
}
