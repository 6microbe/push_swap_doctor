/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick3_scan.c                                      :+:      :+:    :+:   */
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
** First touch of x in the run: it goes to zone (0 low, 1 mid, 2 high).
** pushed: a pb (or pa), whose order is followed (dir, as in t_qrun).
*/
static int	touch(t_q3 *s, int x, int zone, int pushed)
{
	if (s->seen[x] == s->r.start)
		return (0);
	s->seen[x] = s->r.start;
	s->zone[x] = zone;
	s->x = x;
	if (!pushed)
		return (1);
	if (s->r.last >= 0)
		s->r.dir |= 1 + (x < s->r.last);
	s->r.last = x;
	s->r.open = x;
	return (1);
}

/*
** The number just pushed, still on top, goes one zone further: rb sends
** it to the bottom of B (A split: mid to low), ra to the bottom of A (B
** split: high to mid).
*/
static int	move(t_q3 *s, const t_stack *st, int from, int to)
{
	if (st->size == 0 || s->r.open < 0 || st->v[0] != s->r.open
		|| s->zone[s->r.open] != from)
		return (0);
	s->zone[s->r.open] = to;
	s->x = s->r.open;
	s->r.open = -1;
	return (1);
}

/*
** Whether op fits the run. 1: a split of A, 2: a split of B.
*/
static int	step(t_q3 *s, int op)
{
	const t_ps	*ps;
	int			k;

	ps = s->ps;
	k = s->r.kind;
	s->x = -1;
	if (k == 1 && (op == PB || op == RA) && ps->a.size > 0)
		return (touch(s, ps->a.v[0], 1 + (op == RA), op == PB));
	if (k == 1 && op == RB)
		return (move(s, &ps->b, 1, 0));
	if (k == 2 && (op == PA || op == RB) && ps->b.size > 0)
		return (touch(s, ps->b.v[0], 2 * (op == PA), op == PA));
	if (k == 2 && op == RA)
		return (move(s, &ps->a, 2, 1));
	return (0);
}

static void	run_open(t_q3 *s, int op, int i)
{
	memset(&s->r, 0, sizeof(s->r));
	s->x = -1;
	s->r.start = i;
	s->r.open = -1;
	s->r.last = -1;
	s->r.kind = (op == PB || op == RA) + 2 * (op == PA || op == RB);
	if (s->r.kind && !step(s, op))
		s->r.kind = 0;
}

/*
** Plays all the moves. A run ends at a move that does not fit, or when a
** number comes back; a new one starts at that move.
*/
void	quick3_scan(t_q3 *s)
{
	int	i;

	run_open(s, -1, 0);
	i = -1;
	while (++i < s->ops->count)
	{
		if (!s->r.kind || !step(s, s->ops->op[i]))
		{
			quick3_close(s, i);
			run_open(s, s->ops->op[i], i);
		}
		s->q->who[i] = s->x;
		apply_op(s->ps, s->ops->op[i]);
	}
	quick3_close(s, s->ops->count);
}
