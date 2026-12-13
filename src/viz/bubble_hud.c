/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bubble_hud.c                                       :+:      :+:    :+:   */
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
** The pass being played: the first one that ends at index or after, or
** -1 once all are played.
*/
static int	pass_now(const t_bubble *b, int index)
{
	int	lo;
	int	hi;
	int	mid;

	lo = 0;
	hi = b->passes;
	while (lo < hi)
	{
		mid = (lo + hi) / 2;
		if (b->end[mid] < index)
			lo = mid + 1;
		else
			hi = mid;
	}
	if (lo >= b->passes)
		return (-1);
	return (lo);
}

/*
** Bubble: the 2 numbers on top of A (the next sa compares them) in
** white, the rest in their usual color.
*/
int	bubble_color(t_viz *v, int rank, int in_a)
{
	if (in_a && v->ps.a.size > 1 && pass_now(&v->r->bb, v->index) >= 0
		&& (rank == v->ps.a.v[0] || rank == v->ps.a.v[1]))
		return (C_PLACE);
	return (bar_color(v, rank));
}

/*
** "bubble: pass 3 / 84, 12 swaps in this pass", or no swap at all.
*/
void	draw_bubble(t_viz *v)
{
	const t_bubble	*b;
	char			buf[112];
	int				k;

	b = &v->r->bb;
	if (b->passes == 0)
		return ;
	k = pass_now(b, v->index);
	if (k < 0)
		snprintf(buf, sizeof(buf), "bubble done: %d passes, %d swaps, %d "
			"full turn(s) of A without a swap (+%d)", b->passes, b->total,
			b->empty, b->empty_moves);
	else if (b->swaps[k] == 0)
		snprintf(buf, sizeof(buf), "bubble: pass %d / %d, no swap in this "
			"pass: A only turns", k + 1, b->passes);
	else
		snprintf(buf, sizeof(buf), "bubble: pass %d / %d, %d swaps in this "
			"pass", k + 1, b->passes, b->swaps[k]);
	if (k >= 0)
		mlx_string_put(v->mlx, v->win, 20 + 84, LABEL_Y, C_DIM,
			"white: the next sa compares them");
	mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_BIT, buf);
}
