/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   options.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include "ps_doctor.h"

/*
** The options of push_swap (new subject) given to ps_doctor. They are kept
** apart from the numbers and passed on to push_swap as they are.
*/
t_opts	*options(void)
{
	static t_opts	opts;

	return (&opts);
}

static int	is_ps_flag(const char *s)
{
	return (!strcmp(s, "--simple") || !strcmp(s, "--medium")
		|| !strcmp(s, "--complex") || !strcmp(s, "--adaptive")
		|| !strcmp(s, "--bench"));
}

/*
** --chunks N, an option of ps_doctor itself: how many chunks to show.
*/
static int	take_chunks(t_opts *o, char **argv, int in, int argc)
{
	const char	*s;
	int			n;

	if (strcmp(argv[in], "--chunks") || in + 1 >= argc)
		return (0);
	s = argv[in + 1];
	n = 0;
	while (*s >= '0' && *s <= '9' && n <= MAX_CHUNKS)
		n = n * 10 + *s++ - '0';
	if (*s || n < 1 || n > MAX_CHUNKS)
		return (0);
	o->chunks = n;
	return (1);
}

/*
** Takes the push_swap options (and --chunks N, --old-scale) out of argv.
** Returns the new argc.
*/
int	take_flags(int argc, char **argv)
{
	t_opts	*o;
	int		in;
	int		out;

	o = options();
	in = 1;
	out = 1;
	while (in < argc)
	{
		if (take_chunks(o, argv, in, argc))
			in++;
		else if (!strcmp(argv[in], "--old-scale"))
			o->old_scale = 1;
		else if (is_ps_flag(argv[in]) && o->count < MAX_FLAGS)
		{
			o->flags[o->count++] = argv[in];
			o->bench |= !strcmp(argv[in], "--bench");
		}
		else
			argv[out++] = argv[in];
		in++;
	}
	argv[out] = NULL;
	return (out);
}

/*
** The options as one string to paste after a path: " --complex" or "".
*/
const char	*flags_text(void)
{
	static char	text[128];
	t_opts		*o;
	int			len;
	int			i;

	o = options();
	len = 0;
	text[0] = '\0';
	i = -1;
	while (++i < o->count && len < (int) sizeof(text) - 1)
		len += snprintf(text + len, sizeof(text) - len, " %s", o->flags[i]);
	return (text);
}
