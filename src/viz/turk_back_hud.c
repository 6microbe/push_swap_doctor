/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_back_hud.c                                    :+:      :+:    :+:   */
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
** Its place in A: under the smallest bigger rank, else under the smallest.
*/
static int	place_in_a(const t_stack *a, int pick)
{
	int	over;
	int	low;
	int	i;

	over = -1;
	low = -1;
	i = -1;
	while (++i < a->size)
	{
		if (low < 0 || a->v[i] < low)
			low = a->v[i];
		if (a->v[i] > pick && (over < 0 || a->v[i] < over))
			over = a->v[i];
	}
	if (over < 0)
		return (low);
	return (over);
}

/*
** On the way back (after the first pa): in B, the number the next pa
** takes in yellow, a cheaper one in turquoise when there was one, the
** others dim. In A, the number it will sit on in white.
*/
int	back_color(t_viz *v, int rank, int in_a)
{
	const t_turk	*t;
	int				k;

	t = &v->r->tb;
	k = turk_next(t, v->index);
	if (k >= 0 && in_a && rank == place_in_a(&v->ps.a, t->pick[k]))
		return (C_PLACE);
	if (k < 0 || in_a)
		return (bar_color(v, rank));
	if (rank == t->pick[k])
		return (C_BIT);
	if (rank == t->best[k] && t->cost[k] > t->low[k])
		return (C_WIN);
	return (C_OUT);
}

/*
** "next pa: rank 42, 5 moves   cheaper: rank 17, 2 moves", from the
** first pa on. Returns 1 when it drew (the Turk push line is then left).
*/
int	draw_back(t_viz *v)
{
	const t_turk	*t;
	char			buf[112];
	int				k;

	t = &v->r->tb;
	if (t->count == 0 || v->index <= t->start)
		return (0);
	k = turk_next(t, v->index);
	if (k < 0)
		snprintf(buf, sizeof(buf), "A in order: %d / %d returns were not "
			"the cheapest, +%d moves at the time of each choice", t->worse,
			t->count, t->extra);
	else if (t->cost[k] > t->low[k])
		snprintf(buf, sizeof(buf), "next pa: rank %d, %d moves   cheaper: "
			"rank %d, %d moves", t->pick[k], t->cost[k], t->best[k],
			t->low[k]);
	else
		snprintf(buf, sizeof(buf), "next pa: rank %d, %d moves = the "
			"cheapest", t->pick[k], t->cost[k]);
	if (k >= 0)
		mlx_string_put(v->mlx, v->win, 20 + 84, LABEL_Y, C_DIM,
			"white: where it lands");
	mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_BIT, buf);
	return (1);
}
