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
** Takes the push_swap options out of argv. Returns the new argc.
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
		if (is_ps_flag(argv[in]) && o->count < MAX_FLAGS)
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

/*
** Writes the options in av from av[1]. Returns how many: the numbers go
** after them. With copy, each one is a strdup (freed with free_argv).
*/
int	put_flags(char **av, int copy)
{
	t_opts	*o;
	int		i;

	o = options();
	i = -1;
	while (++i < o->count)
	{
		av[i + 1] = o->flags[i];
		if (copy)
			av[i + 1] = strdup(o->flags[i]);
		if (!av[i + 1])
			return (-1);
	}
	return (o->count);
}
