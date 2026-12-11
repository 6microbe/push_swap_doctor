/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pass.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

static int	keep_original(t_pass *p, int before)
{
	p->out.count = before;
	while (p->out.count - before < p->seg.count)
		if (!ops_push(&p->out, p->seg.orig[p->out.count - before]))
			return (0);
	return (1);
}

/*
** Rewrites the moves since the last push. Never makes them longer.
*/
static int	close_segment(t_pass *p)
{
	int	before;
	int	written;

	if (p->seg.count == 0)
		return (1);
	p->seg.na = reduce_stack(p->seg.a, p->seg.na, p->ps.a.size + !p->ps.a.size);
	p->seg.nb = reduce_stack(p->seg.b, p->seg.nb, p->ps.b.size + !p->ps.b.size);
	before = p->out.count;
	if (!merge_stacks(&p->seg, &p->out))
		return (0);
	written = p->out.count - before;
	if (written > p->seg.count && !keep_original(p, before))
		return (0);
	written = p->out.count - before;
	while (before < p->out.count)
		p->origin[before++] = p->seg.start;
	if (p->r && written < p->seg.count)
		add_spot(p->r, p->seg.start, p->seg.count - written, SPOT_MOVES);
	p->seg.count = 0;
	p->seg.na = 0;
	p->seg.nb = 0;
	return (1);
}

static int	handle_op(t_pass *p, int op, int i)
{
	if (op != PA && op != PB)
	{
		seg_add(p, op, i);
		return (1);
	}
	if (!close_segment(p))
		return (0);
	if (!apply_op(&p->ps, op))
	{
		if (p->r)
			add_spot(p->r, i, 1, SPOT_EMPTY);
		return (1);
	}
	p->origin[p->out.count] = i;
	return (ops_push(&p->out, op));
}

/*
** One pass over ops: rewrites each part between pushes, then removes
** pb/pa pairs. Spots are recorded in r when r is not NULL.
*/
int	optimize_pass(const int *ranks, int n, t_ops *ops, t_report *r)
{
	t_pass	p;
	int		i;
	int		ok;

	if (!pass_init(&p, ranks, n, ops->count))
		return (0);
	p.r = r;
	ok = 1;
	i = 0;
	while (ok && i < ops->count)
	{
		ok = handle_op(&p, ops->op[i], i);
		i++;
	}
	ok = ok && close_segment(&p) && remove_push_pairs(&p);
	if (ok)
	{
		ops_free(ops);
		*ops = p.out;
		p.out.op = NULL;
	}
	pass_free(&p);
	return (ok);
}
