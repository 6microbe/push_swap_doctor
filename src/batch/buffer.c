/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buffer.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

/*
** Appends len bytes to a growing byte buffer (t_ops used as raw bytes).
*/
int	append(t_ops *buf, const char *data, long len)
{
	char	*bigger;
	int		cap;

	if (buf->count + len > buf->cap)
	{
		cap = buf->cap * 2 + len + 4096;
		bigger = malloc(cap);
		if (!bigger)
		{
			free(buf->op);
			buf->op = NULL;
			buf->count = 0;
			buf->cap = 0;
			return (0);
		}
		if (buf->count)
			memcpy(bigger, buf->op, buf->count);
		free(buf->op);
		buf->op = bigger;
		buf->cap = cap;
	}
	memcpy(buf->op + buf->count, data, len);
	buf->count += len;
	return (1);
}

/*
** Ends the buffer with a NUL and hands it over as a string.
*/
char	*buf_text(t_ops *buf)
{
	char	*text;

	if (!append(buf, "", 1))
		return (NULL);
	text = buf->op;
	buf->op = NULL;
	buf->count = 0;
	buf->cap = 0;
	return (text);
}
