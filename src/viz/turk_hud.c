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
** The next pb (or pa) to be played, the first one at index or after, or
** -1 once that phase is over.
*/
int	turk_next(const t_turk *t, int index)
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
** Its place in B: under the biggest smaller rank, else under the biggest.
*/
static int	place_in_b(const t_stack *b, int pick)
{
	int	under;
	int	top;
	int	i;

	under = -1;
	top = -1;
	i = -1;
	while (++i < b->size)
	{
		if (b->v[i] > top)
			top = b->v[i];
		if (b->v[i] < pick && b->v[i] > under)
			under = b->v[i];
	}
	if (under < 0)
		return (top);
	return (under);
}

/*
** While pushing: in A, the number the next pb pushes in yellow, a cheaper
** one in turquoise when there was one, the others dim. In B, the number
** it will sit on in white.
*/
int	turk_color(t_viz *v, int rank, int in_a)
{
	const t_turk	*t;
	int				k;

	t = &v->r->tk;
	k = turk_next(t, v->index);
	if (k >= 0 && !in_a && rank == place_in_b(&v->ps.b, t->pick[k]))
		return (C_PLACE);
	if (k < 0 || !in_a)
		return (bar_color(v, rank));
	if (rank == t->pick[k])
		return (C_BIT);
	if (rank == t->best[k] && t->cost[k] > t->low[k] && !t->insert)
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
	if (draw_back(v) || t->count == 0 || draw_insert(v))
		return ;
	k = turk_next(t, v->index);
	if (k < 0)
		snprintf(buf, sizeof(buf), "B in order: %d / %d pushes were not "
			"the cheapest, +%d moves at the time of each choice", t->worse,
			t->count, t->extra);
	else if (t->cost[k] > t->low[k])
		snprintf(buf, sizeof(buf), "next pb: rank %d, %d moves   cheaper: "
			"rank %d, %d moves", t->pick[k], t->cost[k], t->best[k],
			t->low[k]);
	else
		snprintf(buf, sizeof(buf), "next pb: rank %d, %d moves = the "
			"cheapest", t->pick[k], t->cost[k]);
	if (k >= 0)
		mlx_string_put(v->mlx, v->win, 20 + v->half_w + 84, LABEL_Y, C_DIM,
			"white: where it lands");
	mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_BIT, buf);
}
