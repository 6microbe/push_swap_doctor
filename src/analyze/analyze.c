/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   analyze.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

static int	final_state(const int *ranks, int n, const t_ops *ops, t_ps *ps)
{
	if (!ps_init(ps, ranks, n))
		return (0);
	replay(ps, ops, ops->count);
	return (1);
}

static int	same_final(const int *ranks, int n, const t_ops *x, const t_ops *y)
{
	t_ps	a;
	t_ps	b;
	int		same;

	if (!final_state(ranks, n, x, &a))
		return (0);
	if (!final_state(ranks, n, y, &b))
	{
		ps_free(&a);
		return (0);
	}
	same = a.a.size == b.a.size && a.b.size == b.b.size
		&& !memcmp(a.a.v, b.a.v, sizeof(int) * a.a.size)
		&& !memcmp(a.b.v, b.b.v, sizeof(int) * a.b.size);
	ps_free(&a);
	ps_free(&b);
	return (same);
}

static int	cmp_spot(const void *x, const void *y)
{
	const t_spot	*a;
	const t_spot	*b;

	a = x;
	b = y;
	if (a->saved != b->saved)
		return (b->saved - a->saved);
	return (a->index - b->index);
}

static int	finish(const int *ranks, int n, const t_ops *ops, t_report *r)
{
	t_ps	end;

	if (!same_final(ranks, n, ops, &r->best))
	{
		report_free(r);
		if (!ops_copy(&r->best, ops))
			return (0);
	}
	r->saved = ops->count - r->best.count;
	if (r->nspots > 1)
		qsort(r->spots, r->nspots, sizeof(t_spot), cmp_spot);
	if (!final_state(ranks, n, ops, &end))
		return (0);
	r->sorted = is_sorted(&end);
	ps_free(&end);
	find_chunks(ranks, n, ops, r);
	find_quick(ranks, n, ops, r);
	find_turk(ranks, n, ops, r);
	find_turk_back(ranks, n, ops, r);
	find_select(ranks, n, ops, r);
	find_bubble(ranks, n, ops, r);
	find_merge(ranks, n, ops, r);
	return (1);
}

/*
** Finds wasted moves. r->best is a shorter output with the same result.
** If the check fails (should never happen), nothing is suggested.
*/
int	analyze(const int *ranks, int n, const t_ops *ops, t_report *r)
{
	int		passes;
	int		before;

	memset(r, 0, sizeof(*r));
	if (!ops_copy(&r->best, ops) || !optimize_pass(ranks, n, &r->best, r))
		return (0);
	passes = 1;
	before = ops->count;
	while (passes++ < MAX_PASSES && r->best.count < before)
	{
		before = r->best.count;
		if (!optimize_pass(ranks, n, &r->best, NULL))
			return (0);
	}
	return (finish(ranks, n, ops, r));
}
