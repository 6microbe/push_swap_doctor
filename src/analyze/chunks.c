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

static int	first_pa(const t_ops *ops)
{
	int	i;

	i = 0;
	while (i < ops->count && ops->op[i] != PA)
		i++;
	return (i);
}

/*
** The ranks pushed to B before the first pa, in push order, in out.
** Returns how many, or -1 without memory.
*/
static int	pushed_ranks(const int *ranks, int n, const t_ops *ops, int *out)
{
	t_ps	ps;
	int		end;
	int		before;
	int		m;
	int		i;

	if (!ps_init(&ps, ranks, n))
		return (-1);
	end = first_pa(ops);
	m = 0;
	i = -1;
	while (++i < end)
	{
		before = ps.b.size;
		apply_op(&ps, ops->op[i]);
		if (ops->op[i] == PB && ps.b.size > before)
			out[m++] = ps.b.v[0];
	}
	ps_free(&ps);
	return (m);
}

/*
** Replaces each rank by its order among the pushed ranks (0 = smallest).
*/
static int	to_order(int *q, int m, int n)
{
	int	*below;
	int	i;

	below = calloc(n + 1, sizeof(int));
	if (!below)
		return (0);
	i = -1;
	while (++i < m)
		below[q[i] + 1] = 1;
	i = 0;
	while (++i <= n)
		below[i] += below[i - 1];
	i = -1;
	while (++i < m)
		q[i] = below[q[i]];
	free(below);
	return (1);
}

/*
** p: the pushed ranks, with room for their orders after n ints.
** Only clean cuts count: a chunk sort pushes a whole chunk before the next
** one. A sliding window never leaves B with exactly the smallest numbers,
** so it shows no chunks (allowing a few late numbers made it look like
** chunks: that would be a guess, not something the moves show).
*/
static void	detect(t_chunks *c, const int *p, int m, int n)
{
	int	*q;
	int	k;

	q = (int *)p + n;
	memcpy(q, p, sizeof(int) * m);
	if (!to_order(q, m, n))
		return ;
	k = chunk_cuts(q, m, c->size);
	if (!chunks_look_real(q, m, c->size, k))
	{
		find_window(c, p, q, m);
		return ;
	}
	c->k = k;
	chunk_ids(c, p, q, m);
}

/*
** Chunks of the push phase (before the first pa), seen from the moves only.
** Nothing is shown when they are not clear: c->k stays 0.
*/
int	find_chunks(const int *ranks, int n, const t_ops *ops, t_report *r)
{
	t_chunks	*c;
	int			*p;

	c = &r->ch;
	memset(c, 0, sizeof(*c));
	c->end = first_pa(ops);
	c->id = malloc(sizeof(int) * n);
	c->size = calloc(2 * (MAX_CHUNKS + 1), sizeof(int));
	p = malloc(sizeof(int) * 2 * n + 1);
	c->pushed = -1;
	if (c->id && c->size && p)
		c->pushed = pushed_ranks(ranks, n, ops, p);
	if (c->pushed >= 0)
		memset(c->id, -1, sizeof(int) * n);
	if (c->pushed >= 0 && options()->chunks)
		forced_chunks(c, n, options()->chunks);
	else if (c->pushed >= n - 5 && c->pushed >= MIN_PUSHED)
		detect(c, p, c->pushed, n);
	if (c->window)
		window_bounds(c, ranks, n, ops);
	free(p);
	if (c->k == 0 && c->window == 0)
		chunks_free(c);
	c->n = n;
	return (c->pushed >= 0);
}
