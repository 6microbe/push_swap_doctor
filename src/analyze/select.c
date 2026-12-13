/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   select.c                                           :+:      :+:    :+:   */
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
** Moves to bring rank to the top of a: ra from above, rra from below.
*/
static int	shortest(const t_stack *a, int rank)
{
	int	p;

	p = 0;
	while (p < a->size && a->v[p] != rank)
		p++;
	if (p < a->size - p)
		return (p);
	return (a->size - p);
}

static void	note(t_sel *s, int moves, int best)
{
	s->count++;
	if (moves > best)
	{
		s->worse++;
		s->extra += moves - best;
	}
}

/*
** Plays the push phase: each pb must push the smallest number of A
** (rank count, since all smaller ones are in B). moves: what the moves
** since the last pb cost, against the shortest way at that time.
*/
static int	scan(t_sel *s, t_ps *ps, const t_ops *ops)
{
	int	moves;
	int	best;
	int	i;

	best = shortest(&ps->a, 0);
	moves = 0;
	i = -1;
	while (++i < ops->count && ops->op[i] != PA)
	{
		if (ops->op[i] == PB && (ps->a.size == 0 || ps->a.v[0] != s->count))
			return (0);
		apply_op(ps, ops->op[i]);
		if (ops->op[i] != PB && ++moves)
			continue ;
		note(s, moves, best);
		moves = 0;
		best = shortest(&ps->a, s->count);
	}
	return (1);
}

/*
** A selection sort: each pb pushed the smallest number of A. Only when
** nothing else was seen in the pushes.
*/
int	find_select(const int *ranks, int n, const t_ops *ops, t_report *r)
{
	t_ps	ps;
	int		ok;

	memset(&r->sel, 0, sizeof(r->sel));
	if (r->ch.k || r->ch.window || r->tk.count || r->qk.count
		|| n < MIN_TURK + 2)
		return (1);
	if (!ps_init(&ps, ranks, n))
		return (0);
	ok = scan(&r->sel, &ps, ops);
	ps_free(&ps);
	if (!ok || r->sel.count < MIN_TURK)
		memset(&r->sel, 0, sizeof(r->sel));
	return (1);
}
