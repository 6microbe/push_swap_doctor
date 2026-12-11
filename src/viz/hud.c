/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "mlx.h"
#include "viz.h"

static void	text(t_viz *v, int *xy, int color, const char *s)
{
	mlx_string_put(v->mlx, v->win, xy[0], xy[1], color, (char *)s);
}

static void	draw_status(t_viz *v, int *xy)
{
	char	buf[96];
	char	g[4];

	snprintf(buf, sizeof(buf), "op %d / %d   speed %d ops/s",
		v->index, v->ops->count, ops_per_second(v->speed));
	text(v, xy, C_TEXT, buf);
	xy[0] += 330;
	if (v->index > 0 && v->wasted[v->index - 1])
		text(v, xy, C_WASTE, "wasted move here");
	else if (v->index > 0)
		text(v, xy, C_DIM, op_name(v->ops->op[v->index - 1]));
	xy[0] += 200;
	g[0] = '-';
	g[1] = '\0';
	grade(v->n, v->ops->count, g);
	snprintf(buf, sizeof(buf), "grade %s   wasted %d", g, v->r->saved);
	text(v, xy, C_TEXT, buf);
}

void	draw_hud(t_viz *v)
{
	int	xy[2];

	xy[0] = 20;
	xy[1] = 30;
	draw_status(v, xy);
	xy[0] = 20;
	xy[1] = 55;
	text(v, xy, C_DIM, "stack A");
	xy[0] = 20 + HALF_W + 14;
	text(v, xy, C_DIM, "stack B");
	xy[0] = 20;
	xy[1] = 770;
	text(v, xy, C_DIM, "space play/pause   left/right step   "
		"up/down speed   home/end jump   esc quit");
	xy[0] = WIN_W - 230;
	text(v, xy, C_WASTE, "pink marks = wasted moves");
}
