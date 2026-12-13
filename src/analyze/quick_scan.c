/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick_scan.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include <string.h>
#include "ps_doctor.h"

/*
** 1: a move of a split of A (pb, ra), 2: of B (pa, rb), 0: anything else.
** x: the rank it moves.
*/
static int	op_kind(const t_ps *ps, int op, int *x)
{
	*x = -1;
	if ((op == PB || op == RA) && ps->a.size > 0)
		*x = ps->a.v[0];
	if ((op == PB || op == RA) && ps->a.size > 0)
		return (1);
	if ((op == PA || op == RB) && ps->b.size > 0)
		*x = ps->b.v[0];
	return (2 * (*x >= 0));
}

static void	run_open(t_qrun *r, int kind, int i)
{
	memset(r, 0, sizeof(*r));
	r->kind = kind;
	r->start = i;
	r->lo_push = INT_MAX;
	r->lo_kept = INT_MAX;
	r->hi_push = -1;
	r->hi_kept = -1;
	r->last = -1;
}

/*
** x pushed or kept (rotated). dir: 1 when a push went up, 2 when one went
** down; 3 is a mixed order. Always 1.
*/
static int	run_note(t_qrun *r, int x, int pushed)
{
	if (!pushed)
	{
		r->kept++;
		if (x < r->lo_kept)
			r->lo_kept = x;
		if (x > r->hi_kept)
			r->hi_kept = x;
		return (1);
	}
	if (r->last >= 0)
		r->dir |= 1 + (x < r->last);
	r->last = x;
	r->moved++;
	if (x < r->lo_push)
		r->lo_push = x;
	if (x > r->hi_push)
		r->hi_push = x;
	return (1);
}

/*
** Keeps the run if it is a split (see t_part).
*/
static void	run_close(t_quick *q, const t_qrun *r, int end)
{
	t_part	*p;

	if (!r->kind || r->moved < 3 || r->kept < 1 || r->dir != 3)
		return ;
	if ((r->kind == 1 && r->hi_push > r->lo_kept)
		|| (r->kind == 2 && r->lo_push < r->hi_kept))
		return ;
	p = &q->p[q->count++];
	p->start = r->start;
	p->end = end;
	p->moved = r->moved;
	p->in_a = (r->kind == 1);
	p->split = r->hi_kept + 1;
	if (p->in_a)
		p->split = r->lo_kept;
	q->in_a += p->in_a;
	q->in_b += !p->in_a;
}

/*
** Plays all the moves. A run ends at another kind of move, or when a
** number comes back (a split touches each number once). seen: the run
** that last touched each rank.
*/
int	quick_scan(t_quick *q, t_ps *ps, const t_ops *ops, int *seen)
{
	t_qrun	r;
	int		kind;
	int		x;
	int		i;

	run_open(&r, 0, 0);
	i = -1;
	while (++i < ops->count)
	{
		kind = op_kind(ps, ops->op[i], &x);
		if (kind != r.kind || (kind && seen[x] == r.start))
		{
			run_close(q, &r, i);
			run_open(&r, kind, i);
		}
		q->who[i] = x;
		if (kind && run_note(&r, x, ops->op[i] == PB || ops->op[i] == PA))
			seen[x] = r.start;
		apply_op(ps, ops->op[i]);
	}
	run_close(q, &r, ops->count);
	return (1);
}
