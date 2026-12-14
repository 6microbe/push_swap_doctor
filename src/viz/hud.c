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
	char	g[GRADE_LEN];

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

/*
** Radix sort: which pass, and which bit it looks at (yellow on the bars).
*/
static void	draw_radix(t_viz *v)
{
	char	buf[96];
	int		xy[2];
	int		bit;

	bit = radix_bit(v);
	if (!v->radix || bit < 0 || v->r->ch.k || v->r->qk.count)
		return ;
	snprintf(buf, sizeof(buf), "radix pass %d / %d: looks at bit %d",
		bit + 1, v->bits, bit);
	xy[0] = HUD_X;
	xy[1] = HUD_Y;
	text(v, xy, C_BIT, buf);
	if (v->n > LABEL_MAX || v->area_h / v->n < LABEL_ROOM)
		return ;
	xy[0] = HUD_X + 260;
	text(v, xy, C_DIM, "bars: rank (0 = smallest), binary");
}

void	draw_hud(t_viz *v)
{
	int	xy[2];

	xy[0] = 20;
	xy[1] = 30;
	draw_status(v, xy);
	xy[0] = 20;
	xy[1] = LABEL_Y;
	text(v, xy, C_DIM, "stack A");
	xy[0] = 20 + v->half_w + 14;
	text(v, xy, C_DIM, "stack B");
	draw_radix(v);
	draw_chunks(v);
	draw_turk(v);
	draw_select(v);
	draw_bubble(v);
	draw_merge(v);
	draw_quick(v);
	xy[0] = 20;
	xy[1] = v->h - 30;
	text(v, xy, C_DIM, "space play/pause   left/right step   "
		"up/down speed   home/end jump   esc quit");
	xy[0] = v->w - 230;
	text(v, xy, C_WASTE, "pink marks = wasted moves");
}
