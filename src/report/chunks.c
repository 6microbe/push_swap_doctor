/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunks.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

#define DIM "\033[2m"
#define RESET "\033[0m"

/*
** Chunks are expected: asked with --chunks, or the strategy push_swap
** announces (--bench) is a chunk sort. Then "not detected" is worth saying.
*/
int	chunks_expected(void)
{
	const char	*s;

	s = options()->strategy;
	return (options()->chunks || strstr(s, "hunk") || strstr(s, "edium")
		|| strstr(s, "\xe2\x88\x9a") || strstr(s, "sqrt"));
}

/*
** range: {smallest chunk, biggest chunk}.
*/
static void	size_range(const t_chunks *c, int *range)
{
	int	j;

	range[0] = c->size[0];
	range[1] = c->size[0];
	j = 0;
	while (++j < c->k)
	{
		if (c->size[j] < range[0])
			range[0] = c->size[j];
		if (c->size[j] > range[1])
			range[1] = c->size[j];
	}
}

static void	print_sizes(const t_chunks *c)
{
	int	range[2];
	int	j;

	size_range(c, range);
	if (range[1] - range[0] <= 1)
		out(" of about %d numbers", range[0]);
	else if (c->k <= 8)
	{
		out(":");
		j = -1;
		while (++j < c->k)
			out(" %d", c->size[j]);
		out(" numbers");
	}
	else
		out(" of %d to %d numbers", range[0], range[1]);
}

/*
** "Window" line: the width only when the moves tell it for sure, else
** the least and the most it can be.
*/
static void	print_window(const t_chunks *c)
{
	if (!c->window)
		return ;
	if (c->window_max == c->window)
		out("Window      sliding, %d wide: pb when rank <= (numbers in B) + "
			"%d (rank 0 = smallest)\n", c->window, c->window);
	else if (c->window_max > c->window)
		out("Window      sliding, %d to %d wide: pb when rank <= (numbers in "
			"B) + %d to %d\n            (the moves do not tell which; rank "
			"0 = smallest)\n", c->window, c->window_max, c->window,
			c->window_max);
	else
		out("Window      sliding, at least %d wide: pb when rank <= (numbers "
			"in B) + %d or more\n            (rank 0 = smallest)\n",
			c->window, c->window);
}

/*
** "Chunks" line, or "Window" for a sliding window: what the pushes to B
** show. Only when it is clear, or when asked: then "not detected" is said
** rather than a guess. The "Turk" line comes first, when B was in order.
*/
void	print_chunks(const t_report *r)
{
	print_turk(r);
	print_select(r);
	print_bubble(&r->bb);
	print_merge(&r->mg);
	print_quick(r);
	print_window(&r->ch);
	if (r->ch.k == 0 && r->ch.window == 0 && chunks_expected())
		out("Chunks      " DIM "not detected: no clear rank ranges in the "
			"pushes to B" RESET "\n");
	if (r->ch.k == 0)
		return ;
	out("Chunks      %d", r->ch.k);
	print_sizes(&r->ch);
	if (r->ch.forced)
		out(DIM " (from --chunks)" RESET);
	else
		out("\n            O(n sqrt n): a chunk sort, also called block, "
			"bucket or range sort");
	out("\n");
}
