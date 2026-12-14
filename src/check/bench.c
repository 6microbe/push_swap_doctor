/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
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

#define DIM "\033[2m"
#define RESET "\033[0m"

/*
** Copies what follows "key" on its line of err, like "Adaptive / O(n^2)"
** after "strategy:".
*/
static void	copy_field(const char *err, const char *key, char *dst, int size)
{
	const char	*s;
	int			len;

	s = strstr(err, key);
	if (!s)
		return ;
	s += strlen(key);
	while (*s == ' ' || *s == '\t')
		s++;
	len = 0;
	while (s[len] && s[len] != '\n' && s[len] != '\r' && len < size - 1)
		len++;
	memcpy(dst, s, len);
	dst[len] = '\0';
}

static void	read_bench(const char *err)
{
	if (!err)
		return ;
	copy_field(err, "strategy:", options()->strategy, 64);
	copy_field(err, "disorder:", options()->disorder, 24);
}

/*
** Runs push_swap with --bench once (added when not given yet). When it
** answers Error (on stderr, or on stdout as some do), it is from the old
** subject: grades then follow the old scale. Silence, a crash or a hang
** proves nothing: no change.
** Returns 0 when push_swap could not be started (b is still freed safe).
*/
int	probe_scale(const char *path, const int *values, int n, t_exec *b)
{
	t_opts	*o;
	int		added;
	int		ok;

	o = options();
	added = !o->bench && o->count < MAX_FLAGS;
	if (added)
		o->flags[o->count++] = "--bench";
	ok = run_program(path, values, n, b);
	if (added)
		o->count--;
	if (ok && !b->signal && !b->timed_out
		&& ((b->err && strstr(b->err, "Error"))
			|| (b->text && !strncmp(b->text, "Error", 5))))
		o->old_scale = 1;
	return (ok);
}

/*
** The strategy push_swap picks, read from its --bench lines (new subject).
** The report always comes from the run without --bench: here push_swap
** runs once more, with it, and an old push_swap that refuses it only
** switches the grades to the old scale.
*/
void	find_strategy(const char *path, const int *values, int n,
	const t_exec *ex)
{
	t_exec	b;

	if (options()->bench || options()->count >= MAX_FLAGS)
	{
		read_bench(ex->err);
		return ;
	}
	if (probe_scale(path, values, n, &b) && !b.signal && !b.timed_out
		&& !b.exit_code)
		read_bench(b.err);
	free(b.text);
	free(b.err);
}

/*
** "Strategy" line of the report: what push_swap says it picked, or at
** least the option it was given.
*/
void	print_strategy(void)
{
	t_opts	*o;
	int		i;

	o = options();
	i = 0;
	while (i < o->count && !strcmp(o->flags[i], "--bench"))
		i++;
	if (o->strategy[0])
		out("Strategy    %s", o->strategy);
	else if (i < o->count)
		out("Strategy    %s (asked)", o->flags[i]);
	if (o->strategy[0] && o->disorder[0])
		out(DIM "   (disorder %s)" RESET, o->disorder);
	if (o->strategy[0] || i < o->count)
		out("\n");
}
