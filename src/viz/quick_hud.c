/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick_hud.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "mlx.h"
#include "viz.h"

/*
** The split the next move belongs to, or -1.
*/
int	cur_part(const t_quick *q, int index)
{
	int	lo;
	int	hi;
	int	mid;

	lo = 0;
	hi = q->count;
	while (lo < hi)
	{
		mid = (lo + hi) / 2;
		if (q->p[mid].start <= index)
			lo = mid + 1;
		else
			hi = mid;
	}
	if (lo == 0 || index >= q->p[lo - 1].end)
		return (-1);
	return (lo - 1);
}

/*
** mark[rank] == k: the split k touches that number.
*/
void	mark_part(t_viz *v, int k)
{
	const t_part	*p;
	int				j;

	if (v->mark_part == k)
		return ;
	p = &v->r->qk.p[k];
	j = p->start - 1;
	while (++j < p->end)
		if (v->r->qk.who[j] >= 0)
			v->mark[v->r->qk.who[j]] = k;
	v->mark_part = k;
}

/*
** During a split, in the stack it splits: the numbers it pushes in
** turquoise, the ones it keeps in blue, the others dim. 2 pivots: see
** quick2_color.
*/
int	quick_color(t_viz *v, int rank, int in_a)
{
	const t_part	*p;
	int				k;

	k = cur_part(&v->r->qk, v->index);
	if (k >= 0 && v->mark && v->r->qk.two)
		return (quick2_color(v, rank, k));
	if (k < 0 || !v->mark || in_a != v->r->qk.p[k].in_a)
		return (bar_color(v, rank));
	mark_part(v, k);
	p = &v->r->qk.p[k];
	if (v->mark[rank] != k)
		return (C_OUT);
	if ((p->in_a && rank < p->split) || (!p->in_a && rank >= p->split))
		return (C_WIN);
	return (C_STAY);
}

/*
** Pushes the split k made before move index.
*/
static int	pushed_yet(const t_viz *v, int k)
{
	int	done;
	int	j;

	done = 0;
	j = v->r->qk.p[k].start - 1;
	while (++j < v->index)
		done += (v->ops->op[j] == PA || v->ops->op[j] == PB);
	return (done);
}

/*
** "split of A: rank < 40 goes to B   7 / 12 pushed" (radix MSD: the
** same, with its splits on the bits of the ranks).
*/
void	draw_quick(t_viz *v)
{
	const t_quick	*q;
	char			buf[112];
	int				k;

	q = &v->r->qk;
	if (q->count == 0 || draw_quick2(v))
		return ;
	k = cur_part(q, v->index);
	snprintf(buf, sizeof(buf), "%s: %d splits around a pivot (%d of "
		"A, %d of B)", &"quicksort\0radix MSD"[10 * (q->msd == 1)],
		q->count, q->in_a, q->in_b);
	if (k >= 0)
		snprintf(buf, sizeof(buf), "%s, split of %c: rank %s %d goes "
			"to %c   %d / %d pushed",
			&"quicksort\0radix MSD"[10 * (q->msd == 1)], "BA"[q->p[k].in_a],
			&"<\0>="[2 * !q->p[k].in_a], q->p[k].split,
			"AB"[q->p[k].in_a], pushed_yet(v, k), q->p[k].moved);
	mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_WIN * (k >= 0)
		+ C_TEXT * (k < 0), buf);
}
