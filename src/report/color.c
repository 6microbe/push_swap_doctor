/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>
#include "ps_doctor.h"

/*
** Colors only in a terminal: not in a file, a pipe or with NO_COLOR set.
*/
static int	use_color(void)
{
	static int	color = -1;

	if (color < 0)
		color = isatty(1) && !getenv("NO_COLOR");
	return (color);
}

/*
** Removes the color codes ("\033[...m") from s, in place.
*/
static void	strip_colors(char *s)
{
	int	in;
	int	out;

	in = 0;
	out = 0;
	while (s[in])
	{
		if (s[in] == '\033' && s[in + 1] == '[')
		{
			while (s[in] && s[in] != 'm')
				in++;
			if (s[in])
				in++;
			continue ;
		}
		s[out++] = s[in++];
	}
	s[out] = '\0';
}

/*
** printf to stdout, without colors when they are not wanted.
*/
int	out(const char *format, ...)
{
	va_list	args;
	char	*text;
	int		len;

	va_start(args, format);
	len = vsnprintf(NULL, 0, format, args);
	va_end(args);
	if (len < 0)
		return (-1);
	text = malloc(len + 1);
	if (!text)
		return (-1);
	va_start(args, format);
	vsnprintf(text, len + 1, format, args);
	va_end(args);
	if (!use_color())
		strip_colors(text);
	fputs(text, stdout);
	free(text);
	return (len);
}
