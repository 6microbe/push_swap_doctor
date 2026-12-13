/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bubble.c                                           :+:      :+:    :+:   */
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

void	bubble_free(t_bubble *b)
{
	free(b->end);
	memset(b, 0, sizeof(*b));
}

/*
** run: ra in a row without a sa. Every n of them is a full turn of A,
** which changes nothing.
*/
static void	close_run(t_bubble *b, int *run, int n)
{
	b->empty += *run / n;
	b->empty_moves += *run / n * n;
	*run = 0;
}

/*
** One move of a bubble sort, or 0 when it is not one: only sa on 2
** numbers out of order, ra and rra. c: {ra so far, rra so far, ra in a
** row without sa}. A pass ends at every n-th ra.
*/
static int	step(t_bubble *b, t_ps *ps, int op, int *c)
{
	if (op == SA && (ps->a.size < 2 || ps->a.v[0] < ps->a.v[1]))
		return (0);
	if (op != SA && op != RA && op != RRA)
		return (0);
	b->swaps[b->passes] += (op == SA);
	b->total += (op == SA);
	c[1] += (op == RRA);
	if (op != RA)
		close_run(b, &c[2], ps->a.size);
	c[2] += (op == RA);
	c[0] += (op == RA);
	apply_op(ps, op);
	return (1);
}

/*
** Plays every move: pass k ends at end[k]. The last pass may be cut short.
*/
static int	scan(t_bubble *b, t_ps *ps, const t_ops *ops, int n)
{
	int	c[3];
	int	i;

	memset(c, 0, sizeof(c));
	i = -1;
	while (++i < ops->count)
	{
		if (!step(b, ps, ops->op[i], c))
			return (0);
		if (ops->op[i] == RA && c[0] % n == 0)
			b->end[b->passes++] = i;
	}
	close_run(b, &c[2], n);
	if (ops->count && (b->passes == 0 || b->end[b->passes - 1] < i - 1))
		b->end[b->passes++] = i - 1;
	return (c[1] <= n);
}

/*
** A bubble sort: only sa (each on 2 numbers out of order) and turns of A,
** in 2 passes at least, with MIN_TURK swaps at least.
*/
int	find_bubble(const int *ranks, int n, const t_ops *ops, t_report *r)
{
	t_bubble	*b;
	t_ps		ps;
	int			ok;

	b = &r->bb;
	memset(b, 0, sizeof(*b));
	if (n < MIN_TURK + 2 || ops->count < 2 * n)
		return (1);
	b->end = calloc(2 * (ops->count / n + 2), sizeof(int));
	if (!b->end || !ps_init(&ps, ranks, n))
	{
		bubble_free(b);
		return (0);
	}
	b->swaps = b->end + ops->count / n + 2;
	ok = scan(b, &ps, ops, n);
	ps_free(&ps);
	if (!ok || b->passes < 2 || b->total < MIN_TURK)
		bubble_free(b);
	return (1);
}
