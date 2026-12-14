/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_back.c                                        :+:      :+:    :+:   */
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
** The pa at index i: what it took (top of B), what that cost after the
** last pa, and the cheapest then. moved: B was rotated to get it on top.
*/
static void	note_back(t_turk *t, const t_scan *s, int i, int moved)
{
	int	k;

	k = t->count++;
	t->at[k] = i;
	t->pick[k] = s->ps.b.v[0];
	t->cost[k] = s->now[t->pick[k]];
	t->best[k] = s->best;
	t->low[k] = s->low;
	t->chosen += moved;
	if (k > 0 && t->pick[k] > t->pick[k - 1])
		t->mixed = 1;
	if (t->cost[k] > t->low[k])
	{
		t->worse++;
		t->extra += t->cost[k] - t->low[k];
	}
}

static int	turns_b(int op)
{
	return (op == RB || op == RR || op == RRB || op == RRR);
}

/*
** Plays the way back, from the first pa: A in order after each pa. Only pa
** and rotations follow, which never put A back in order: TB_ORDER means KO.
** After each pa, every rank of B is priced.
*/
static int	scan_back(t_turk *t, t_scan *s, const t_ops *ops, int n)
{
	int	moved;
	int	op;
	int	i;

	moved = 0;
	i = t->start - 1;
	while (++i < ops->count)
	{
		op = ops->op[i];
		if (op == PA && i > t->start && s->ps.b.size > 0)
			note_back(t, s, i, moved);
		moved = op != PA && (moved || turns_b(op));
		apply_op(&s->ps, op);
		if (op != PA)
			continue ;
		if (!in_order(&s->ps.a, 1))
			return (TB_ORDER);
		if (s->ps.b.size > 0)
			price_b(s, n);
	}
	return (0);
}

/*
** Kept when some pa took a number from below the top of B, not in rank
** order. Otherwise only why is kept (-1, then 0: no memory, or too few pa
** to judge, which a Turk push phase never leaves: no reason is shown).
*/
static void	verdict(t_turk *t, int why)
{
	if (why == 0 && t->count < MIN_TURK)
		why = -1;
	else if (why == 0 && t->chosen == 0)
		why = TB_TOP;
	else if (why == 0 && !t->mixed)
		why = TB_RANK;
	if (why == 0)
		return ;
	turk_free(t);
	t->why = why * (why > 0);
}

/*
** A kept in order while B comes back: each pa can be compared with the
** cheapest one at that time, like the pushes of find_turk.
*/
int	find_turk_back(const int *ranks, int n, const t_ops *ops, t_report *r)
{
	t_turk	*t;
	t_scan	s;
	int		why;

	t = &r->tb;
	memset(t, 0, sizeof(*t));
	if (n < MIN_TURK + 2 || r->qk.count)
		return (1);
	why = -1;
	if (turk_alloc(t, &s, n) && ps_init(&s.ps, ranks, n))
	{
		while (t->start < ops->count && ops->op[t->start] != PA)
			apply_op(&s.ps, ops->op[t->start++]);
		why = back_other_move(ops, t->start);
		if (why == 0)
			why = scan_back(t, &s, ops, n);
		ps_free(&s.ps);
	}
	free(s.idx);
	verdict(t, why);
	return (1);
}
