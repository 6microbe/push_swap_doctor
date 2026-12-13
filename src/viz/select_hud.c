/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   select_hud.c                                       :+:      :+:    :+:   */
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
** Where the smallest number of A sits (0 = top).
*/
static int	min_pos(const t_stack *a)
{
	int	p;
	int	i;

	p = 0;
	i = 0;
	while (++i < a->size)
		if (a->v[i] < a->v[p])
			p = i;
	return (p);
}

/*
** Selection, while pushing: the smallest of A in turquoise, the rest dim.
*/
int	select_color(t_viz *v, int rank, int in_a)
{
	if (!in_a)
		return (bar_color(v, rank));
	if (v->ps.a.size && rank == v->ps.a.v[min_pos(&v->ps.a)])
		return (C_WIN);
	return (C_OUT);
}

/*
** "selection: smallest of A is rank 12, 3 x rra away".
*/
void	draw_select(t_viz *v)
{
	char	buf[96];
	int		p;
	int		len;

	if (v->r->sel.count == 0)
		return ;
	if (v->index >= v->r->ch.end || v->ps.a.size == 0)
	{
		snprintf(buf, sizeof(buf), "selection: %d / %d pushes took the "
			"long way round (+%d moves)", v->r->sel.worse, v->r->sel.count,
			v->r->sel.extra);
		mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_TEXT, buf);
		return ;
	}
	p = min_pos(&v->ps.a);
	len = v->ps.a.size - p;
	if (p < len)
		snprintf(buf, sizeof(buf), "selection: smallest of A is rank %d, "
			"%d x ra away", v->ps.a.v[p], p);
	else
		snprintf(buf, sizeof(buf), "selection: smallest of A is rank %d, "
			"%d x rra away", v->ps.a.v[p], len);
	mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_WIN, buf);
}
