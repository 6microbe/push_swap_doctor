/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <poll.h>
#include <stdio.h>
#include <unistd.h>
#include "ps_doctor.h"

#define READ_SIZE 65536

static char	*grow(char *buf, size_t *cap)
{
	char	*bigger;

	bigger = realloc(buf, *cap * 2 + 1);
	if (!bigger)
		free(buf);
	*cap *= 2;
	return (bigger);
}

/*
** Waits for data on fd. Says once that nothing comes, after the timeout:
** a push_swap that loops forever would leave the user with no clue.
*/
static void	wait_data(int fd, int *warned)
{
	struct pollfd	p;

	p.fd = fd;
	p.events = POLLIN;
	p.revents = 0;
	if (*warned || poll(&p, 1, timeout_s() * 1000) != 0)
		return ;
	*warned = 1;
	fprintf(stderr, "Still waiting for push_swap after %d s: does it loop "
		"forever?\nCtrl+C, then: ./ps_doctor ../push_swap/push_swap "
		"<numbers>\n", timeout_s());
}

static char	*finish(char *buf, size_t len)
{
	if (buf && len >= MAX_OUTPUT)
	{
		free(buf);
		fprintf(stderr, "Error: push_swap printed more than %d MB: does it "
			"loop forever?\n", MAX_OUTPUT >> 20);
		return (NULL);
	}
	if (buf)
		buf[len] = '\0';
	return (buf);
}

/*
** Reads everything from fd into a NUL-terminated string, at most
** MAX_OUTPUT bytes. A NUL byte in the data becomes NUL_MARK.
*/
char	*read_all(int fd)
{
	char	*buf;
	size_t	len;
	size_t	cap;
	ssize_t	got;
	int		warned;

	cap = READ_SIZE;
	len = 0;
	warned = 0;
	buf = malloc(cap + 1);
	got = 1;
	while (buf && got > 0 && len < MAX_OUTPUT)
	{
		if (len == cap)
			buf = grow(buf, &cap);
		if (!buf)
			return (NULL);
		wait_data(fd, &warned);
		got = read(fd, buf + len, cap - len);
		if (got > 0)
			len += mark_nul(buf + len, got);
	}
	return (finish(buf, len));
}

long	mark_nul(char *s, long len)
{
	long	i;

	i = -1;
	while (s && ++i < len)
		if (s[i] == '\0')
			s[i] = NUL_MARK;
	return (len);
}
