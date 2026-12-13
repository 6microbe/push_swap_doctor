/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

/*
** The pb at index i: what it pushed (top of A), what that cost when the
** last pb was played, and the cheapest then. Not mixed: pushed in rank
** order, a selection sort (which keeps B in order too).
*/
static void	note_push(t_turk *t, const t_scan *s, int i, int since)
{
	int	k;

	k = t->count++;
	t->at[k] = i;
	t->spent[k] = since;
	t->pick[k] = s->ps.a.v[0];
	t->cost[k] = s->now[t->pick[k]];
	t->best[k] = s->best;
	t->low[k] = s->low;
	if (k > 0 && t->pick[k] < t->pick[k - 1])
		t->mixed = 1;
	if (t->cost[k] > t->low[k])
	{
		t->worse++;
		t->extra += t->cost[k] - t->low[k];
	}
}

/*
** Plays the push phase (until the first pa). Each pb past the first two
** must leave B in order; after each, every rank of A is priced. chose:
** pb that pushed another number than the top of A after the last pb
** (none for an insertion sort). since: moves since the last pb.
*/
static int	scan(t_turk *t, t_scan *s, const t_ops *ops, int n)
{
	int	since;
	int	top;
	int	i;

	since = 0;
	top = s->ps.a.v[0];
	i = -1;
	while (++i < ops->count && ops->op[i] != PA)
	{
		if (ops->op[i] == PB && s->ps.b.size >= 2 && s->ps.a.size > 0)
			note_push(t, s, i, since);
		since = (since + 1) * (ops->op[i] != PB);
		if (ops->op[i] == PB && s->ps.a.size > 0)
			t->chose += (s->ps.a.v[0] != top);
		apply_op(&s->ps, ops->op[i]);
		if (ops->op[i] == PB && s->ps.a.size > 0)
			top = s->ps.a.v[0];
		if (ops->op[i] != PB || s->ps.b.size < 2)
			continue ;
		if (!in_order(&s->ps.b, 0))
			return (0);
		price_a(s, n);
	}
	return (1);
}

/*
** B kept in order while almost all of A is pushed: each push can be
** compared with the cheapest one at that time. Nothing is shown otherwise.
*/
int	find_turk(const int *ranks, int n, const t_ops *ops, t_report *r)
{
	t_turk	*t;
	t_scan	s;
	int		ok;

	t = &r->tk;
	memset(t, 0, sizeof(*t));
	if (r->ch.k || r->ch.window || r->qk.count || n < MIN_TURK + 2)
		return (1);
	ok = turk_alloc(t, &s, n) && ps_init(&s.ps, ranks, n);
	if (ok)
	{
		ok = scan(t, &s, ops, n) && t->count >= MIN_TURK
			&& t->count + 8 >= n && t->mixed;
		if (ok)
			insertion_verdict(t);
		ps_free(&s.ps);
	}
	free(s.idx);
	if (!ok)
		turk_free(t);
	return (1);
}
