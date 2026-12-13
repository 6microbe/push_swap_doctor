/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   merge_hud.c                                        :+:      :+:    :+:   */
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
** The merge being played or the next one: the first that ends at index or
** after, or -1 once all are played.
*/
static int	merge_now(const t_merge *m, int index)
{
	int	lo;
	int	hi;
	int	mid;

	lo = 0;
	hi = m->count;
	while (lo < hi)
	{
		mid = (lo + hi) / 2;
		if (m->end[mid] < index)
			lo = mid + 1;
		else
			hi = mid;
	}
	if (lo >= m->count)
		return (-1);
	return (lo);
}

/*
** In merge k, before move index: numbers placed so far (one r each),
** and those that came from the other stack (one p each).
*/
static void	placed(const t_viz *v, int k, int *got)
{
	const t_merge	*m;
	int				i;

	m = &v->r->mg;
	got[0] = 0;
	got[1] = 0;
	i = m->start[k] - 1;
	while (++i < v->index)
	{
		got[0] += (v->ops->op[i] == RA + m->stack[k]);
		got[1] += (v->ops->op[i] == PA + m->stack[k]);
	}
}

/*
** During a merge with sure runs: the 2 heads it compares in white (the
** top of each run not used up yet), the rest in their usual color.
*/
int	merge_color(t_viz *v, int rank, int in_a)
{
	const t_merge	*m;
	const t_stack	*own;
	const t_stack	*oth;
	int				got[2];
	int				k;

	m = &v->r->mg;
	k = merge_now(m, v->index);
	if (k < 0 || m->start[k] > v->index || !m->clear[k])
		return (bar_color(v, rank));
	placed(v, k, got);
	own = &v->ps.a;
	oth = &v->ps.b;
	if (m->stack[k])
	{
		own = &v->ps.b;
		oth = &v->ps.a;
	}
	if ((own == &v->ps.a) == in_a && own->size && rank == own->v[0]
		&& got[0] - got[1] < m->same[k])
		return (C_PLACE);
	if ((oth == &v->ps.a) == in_a && oth->size && rank == oth->v[0]
		&& got[1] < m->other[k])
		return (C_PLACE);
	return (bar_color(v, rank));
}

/*
** "merge on A: runs of 25 + 25, 12 / 50 placed", or between merges.
*/
static void	merge_text(const t_viz *v, int k, char *buf)
{
	const t_merge	*m;
	int				got[2];

	m = &v->r->mg;
	if (k >= 0 && m->start[k] <= v->index)
		placed(v, k, got);
	if (k < 0)
		snprintf(buf, 112, "merge done: %d merges, %d block(s) back "
			"on top the long way (+%d)", m->count, m->longway, m->long_extra);
	else if (m->start[k] > v->index)
		snprintf(buf, 112, "merge sort: splitting, merge %d / %d "
			"next", k + 1, m->count);
	else if (m->clear[k])
		snprintf(buf, 112, "merge on %c: runs of %d + %d, %d / %d "
			"placed", 'A' + m->stack[k], m->same[k], m->other[k], got[0],
			m->same[k] + m->other[k]);
	else
		snprintf(buf, 112, "merge on %c: %d placed, %d from %c "
			"(run sizes not sure)", 'A' + m->stack[k], got[0], got[1],
			'B' - m->stack[k]);
}

void	draw_merge(t_viz *v)
{
	const t_merge	*m;
	char			buf[112];
	int				k;

	m = &v->r->mg;
	if (m->count == 0)
		return ;
	k = merge_now(m, v->index);
	merge_text(v, k, buf);
	if (k >= 0 && m->start[k] <= v->index && m->clear[k])
		mlx_string_put(v->mlx, v->win, 20 + 84, LABEL_Y, C_DIM,
			"white: the 2 heads it compares");
	mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_BIT, buf);
}
