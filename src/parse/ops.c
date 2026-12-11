/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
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
** Reads everything from fd into a NUL-terminated string.
*/
char	*read_all(int fd)
{
	char	*buf;
	size_t	len;
	size_t	cap;
	ssize_t	got;

	cap = READ_SIZE;
	len = 0;
	buf = malloc(cap + 1);
	got = 1;
	while (buf && got > 0)
	{
		if (len == cap)
			buf = grow(buf, &cap);
		if (!buf)
			return (NULL);
		got = read(fd, buf + len, cap - len);
		if (got > 0)
			len += got;
	}
	if (buf)
		buf[len] = '\0';
	return (buf);
}

int	op_from_word(const char *word, int len)
{
	int			op;
	const char	*name;

	op = 0;
	while (op < OP_COUNT)
	{
		name = op_name(op);
		if ((int)strlen(name) == len && !strncmp(name, word, len))
			return (op);
		op++;
	}
	return (-1);
}

static int	is_space(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

/*
** Splits text on spaces and new lines. Returns the index + 1 of the first
** unknown word, -1 on malloc failure, or 0 when everything is fine.
*/
int	parse_ops(const char *text, t_ops *ops)
{
	int	start;
	int	i;
	int	op;

	i = 0;
	while (text[i])
	{
		while (is_space(text[i]))
			i++;
		start = i;
		while (text[i] && !is_space(text[i]))
			i++;
		if (i == start)
			break ;
		op = op_from_word(text + start, i - start);
		if (op < 0)
			return (ops->count + 1);
		if (!ops_push(ops, op))
			return (-1);
	}
	return (0);
}
