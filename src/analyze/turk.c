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

void	turk_free(t_turk *t)
{
	free(t->at);
	memset(t, 0, sizeof(*t));
}

/*
** The pb at index i: what it pushed (top of A), what that cost when the
** last pb was played, and the cheapest then. Not mixed: pushed in rank
** order, a selection sort (which keeps B in order too).
*/
static void	note_push(t_turk *t, const t_scan *s, int i)
{
	int	k;

	k = t->count++;
	t->at[k] = i;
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
** must leave B in order; after each, every rank of A is priced.
*/
static int	scan(t_turk *t, t_scan *s, const t_ops *ops, int n)
{
	int	i;

	i = -1;
	while (++i < ops->count && ops->op[i] != PA)
	{
		if (ops->op[i] == PB && s->ps.b.size >= 2 && s->ps.a.size > 0)
			note_push(t, s, i);
		apply_op(&s->ps, ops->op[i]);
		if (ops->op[i] != PB || s->ps.b.size < 2)
			continue ;
		if (!b_in_order(&s->ps.b))
			return (0);
		price_a(s, n);
	}
	return (1);
}

/*
** One block for the five arrays of t, one for the two of s.
*/
static int	turk_alloc(t_turk *t, t_scan *s, int n)
{
	t->at = malloc(sizeof(int) * 5 * n);
	s->idx = malloc(sizeof(int) * 2 * n);
	if (!t->at || !s->idx)
		return (0);
	t->pick = t->at + n;
	t->cost = t->at + 2 * n;
	t->best = t->at + 3 * n;
	t->low = t->at + 4 * n;
	s->now = s->idx + n;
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
		ps_free(&s.ps);
	}
	free(s.idx);
	if (!ok)
		turk_free(t);
	return (1);
}
