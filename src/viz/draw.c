/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mlx.h"
#include "viz.h"

/*
** One color per chunk when chunks are seen, else from blue (small) to
** yellow (big).
*/
int	bar_color(t_viz *v, int rank)
{
	int	t;

	if (v->r->ch.k && v->r->ch.id[rank] >= 0)
		return (chunk_color(v->r->ch.id[rank]));
	t = 255;
	if (v->n > 1)
		t = rank * 255 / (v->n - 1);
	return (((60 + t * 195 / 255) << 16) | ((90 + t / 2) << 8)
		| (255 - t * 3 / 4));
}

/*
** Dark text on a light bar, light text on a dark one.
*/
int	text_on_bar(t_viz *v, int rank)
{
	int	c;

	c = bar_color(v, rank);
	if (((c >> 16) * 299 + ((c >> 8) & 255) * 587 + (c & 255) * 114) / 1000
		> 150)
		return (BG);
	return (C_TEXT);
}

static void	draw_stack(t_viz *v, const t_stack *s, int left)
{
	int	box[4];
	int	i;

	i = 0;
	while (i < s->size)
	{
		box[0] = left;
		box[1] = TOP + i * AREA_H / v->n;
		box[2] = (s->v[i] + 1) * HALF_W / v->n;
		box[3] = TOP + (i + 1) * AREA_H / v->n - box[1];
		if (box[3] > 3)
			box[3]--;
		fill_rect(v, box, stack_color(v, s->v[i], s == &v->ps.a));
		i++;
	}
}

static void	draw_timeline(t_viz *v)
{
	int	box[4];
	int	k;

	box[0] = 20;
	box[1] = LINE_Y;
	box[2] = WIN_W - 40;
	box[3] = 6;
	fill_rect(v, box, 0x2A2A33);
	if (v->ops->count == 0)
		return ;
	box[2] = v->index * (WIN_W - 40) / v->ops->count;
	fill_rect(v, box, C_DONE);
	box[1] = LINE_Y - 6;
	box[2] = 2;
	box[3] = 18;
	k = -1;
	while (++k < v->ops->count)
	{
		box[0] = 20 + k * (WIN_W - 40) / v->ops->count;
		if (v->wasted[k])
			fill_rect(v, box, C_WASTE);
	}
}

void	render(t_viz *v)
{
	int	box[4];

	box[0] = 0;
	box[1] = 0;
	box[2] = WIN_W;
	box[3] = WIN_H;
	fill_rect(v, box, BG);
	draw_stack(v, &v->ps.a, 13);
	draw_stack(v, &v->ps.b, 13 + HALF_W + 14);
	draw_labels(v, 0);
	draw_timeline(v);
	mlx_put_image_to_window(v->mlx, v->win, v->img, 0, 0);
	draw_labels(v, 1);
	draw_hud(v);
}
