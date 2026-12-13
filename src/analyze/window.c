/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <string.h>
#include "ps_doctor.h"

/*
** Sliding window: push the top of A when its order is at most
** (pushed so far) + w, else ra; w grows with n, like 1.5 * sqrt(n).
** The widest jump ahead, q[i] - i, is that w. It must stay small next to
** the number of pushes (a random order jumps almost all the way), and
** above MIN_WINDOW (a selection sort pushes in exact order: 0).
*/
void	find_window(t_chunks *c, const int *p, const int *q, int m)
{
	int	w;
	int	i;

	w = 0;
	i = -1;
	while (++i < m)
		if (q[i] - i > w)
			w = q[i] - i;
	if (w < MIN_WINDOW || w * 4 > m)
		return ;
	c->window = w;
	i = -1;
	while (++i < m)
		c->id[p[i]] = q[i];
}

/*
** below[x]: how many pushed ranks are smaller than x, which is the order
** of x among the pushed ones when x was pushed. below[n]: how many were
** pushed.
*/
static int	*orders_below(const t_chunks *c, int n)
{
	int	*below;
	int	i;

	below = malloc(sizeof(int) * (n + 1));
	if (!below)
		return (NULL);
	below[0] = 0;
	i = -1;
	while (++i < n)
		below[i + 1] = below[i] + (c->id[i] >= 0);
	return (below);
}

/*
** The smallest jump ahead of a number turned away from the top of A (ra,
** rra, rr or rrr while B is still filling): the window is narrower than
** that. -1 when none was turned away.
*/
static int	turned_away(const t_chunks *c, t_ps *ps, const int *below,
	const t_ops *ops)
{
	int	m;
	int	low;
	int	d;
	int	i;

	m = below[ps->a.size];
	low = -1;
	i = -1;
	while (++i < c->end && ps->b.size < m)
	{
		if ((ops->op[i] == RA || ops->op[i] == RRA || ops->op[i] == RR
				|| ops->op[i] == RRR) && ps->a.size)
		{
			d = below[ps->a.v[0]] - ps->b.size;
			if (low < 0 || d < low)
				low = d;
		}
		apply_op(ps, ops->op[i]);
	}
	return (low);
}

/*
** The widest jump seen is only the least the width can be: the moves
** tell the width for sure when a number one step further was turned
** away. window_max: the most it can be (-1: no limit seen). A number
** turned away inside the width breaks the rule: then no window is shown.
*/
void	window_bounds(t_chunks *c, const int *ranks, int n, const t_ops *ops)
{
	t_ps	ps;
	int		*below;
	int		low;

	below = orders_below(c, n);
	low = -2;
	if (below && ps_init(&ps, ranks, n))
	{
		low = turned_away(c, &ps, below, ops);
		ps_free(&ps);
	}
	free(below);
	if (low == -2 || (low >= 0 && low <= c->window))
	{
		c->window = 0;
		memset(c->id, -1, sizeof(int) * n);
		return ;
	}
	c->window_max = -1;
	if (low >= 0)
		c->window_max = low - 1;
}
