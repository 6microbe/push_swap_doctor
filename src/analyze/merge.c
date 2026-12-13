/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   merge.c                                            :+:      :+:    :+:   */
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
** A merge step on stack s at move i: r (its own top to the bottom) is 1
** move, p + r (the top of the other stack) is 2. 0: not a step.
*/
static int	step_len(const t_ops *ops, int i, int s)
{
	if (ops->op[i] == RA + s)
		return (1);
	if (ops->op[i] == PA + s && i + 1 < ops->count
		&& ops->op[i + 1] == RA + s)
		return (2);
	return (0);
}

/*
** The number a step sends to the bottom of s: the top of s, or the top of
** the other stack for p + r.
*/
static int	sent(const t_ps *ps, int s, int len)
{
	const t_stack	*from;

	from = &ps->a;
	if ((s == 1) != (len == 2))
		from = &ps->b;
	if (from->size == 0)
		return (-1);
	return (from->v[0]);
}

/*
** Reads the step at move i on stack s: it goes on the merge being read
** when it sends a bigger number, else it starts a new one.
*/
static void	take(t_merge *m, const t_ps *ps, const t_ops *ops, int *is)
{
	int	len;
	int	v;

	len = step_len(ops, is[0], is[1]);
	v = sent(ps, is[1], len);
	if (m->cur[0] != is[1] || v <= m->cur[2])
	{
		merge_close(m, ps, ops, is[0]);
		m->cur[0] = is[1];
		m->cur[1] = is[0];
		m->cur[3] = 0;
		m->cur[4] = 0;
	}
	m->cur[2] = v;
	m->cur[3] += (len == 1);
	m->cur[4] += (len == 2);
}

/*
** Plays every move, reading merge steps (on the stack of the merge being
** read first).
*/
static void	scan(t_merge *m, t_ps *ps, const t_ops *ops)
{
	int	is[2];
	int	len;

	is[0] = 0;
	while (is[0] < ops->count)
	{
		is[1] = m->cur[0];
		if (is[1] < 0 || !step_len(ops, is[0], is[1]))
			is[1] = !step_len(ops, is[0], 0);
		len = step_len(ops, is[0], is[1]);
		if (len && sent(ps, is[1], len) >= 0)
			take(m, ps, ops, is);
		else
			merge_close(m, ps, ops, is[0]);
		if (!len)
			len = 1;
		while (len--)
			apply_op(ps, ops->op[is[0]++]);
	}
	merge_close(m, ps, ops, is[0]);
}

/*
** A merge sort: n / 2 merges at least, and the last one holds all the
** numbers.
*/
int	find_merge(const int *ranks, int n, const t_ops *ops, t_report *r)
{
	t_merge	*m;
	t_ps	ps;
	int		ok;

	m = &r->mg;
	merge_free(m);
	if (n < MIN_TURK + 2)
		return (1);
	if (!merge_alloc(m, ops->count / 2 + 1) || !ps_init(&ps, ranks, n))
	{
		merge_free(m);
		return (0);
	}
	scan(m, &ps, ops);
	ps_free(&ps);
	ok = m->count >= MIN_TURK && m->count >= n / 2 && m->whole;
	if (!ok)
		merge_free(m);
	return (1);
}
