/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_hud.c                                         :+:      :+:    :+:   */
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
** The next pb to be played (the first one at index or after), or -1 once
** the push phase is over.
*/
static int	next_push(const t_turk *t, int index)
{
	int	lo;
	int	hi;
	int	mid;

	lo = 0;
	hi = t->count;
	while (lo < hi)
	{
		mid = (lo + hi) / 2;
		if (t->at[mid] < index)
			lo = mid + 1;
		else
			hi = mid;
	}
	if (lo >= t->count)
		return (-1);
	return (lo);
}

/*
** In A while pushing: the number the next pb pushes in yellow, a cheaper
** one in turquoise when there was one, the others dim.
*/
int	turk_color(t_viz *v, int rank)
{
	const t_turk	*t;
	int				k;

	t = &v->r->tk;
	k = next_push(t, v->index);
	if (k < 0)
		return (bar_color(v, rank));
	if (rank == t->pick[k])
		return (C_BIT);
	if (rank == t->best[k] && t->cost[k] > t->low[k])
		return (C_WIN);
	return (C_OUT);
}

/*
** "next pb: rank 42, 5 moves   cheapest: rank 17, 2 moves".
*/
void	draw_turk(t_viz *v)
{
	const t_turk	*t;
	char			buf[112];
	int				k;

	t = &v->r->tk;
	if (t->count == 0)
		return ;
	k = next_push(t, v->index);
	if (k < 0)
		snprintf(buf, sizeof(buf), "B in order: %d / %d pushes were not "
			"the cheapest (+%d moves)", t->worse, t->count, t->extra);
	else if (t->cost[k] > t->low[k])
		snprintf(buf, sizeof(buf), "next pb: rank %d, %d moves   cheaper: "
			"rank %d, %d moves", t->pick[k], t->cost[k], t->best[k],
			t->low[k]);
	else
		snprintf(buf, sizeof(buf), "next pb: rank %d, %d moves = the "
			"cheapest", t->pick[k], t->cost[k]);
	mlx_string_put(v->mlx, v->win, 160, 55, C_BIT, buf);
}
