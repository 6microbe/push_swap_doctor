/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunks_hud.c                                       :+:      :+:    :+:   */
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
** One color per chunk: far from each other, and never the pink of the
** wasted moves. Chunks next to each other never share a color.
*/
int	chunk_color(int id)
{
	static const int	colors[] = {0x4E8BFF, 0xFFC93C, 0x2EC4B6, 0xFF8A3D,
		0xA77BFF, 0x7BD88F, 0x5AD1FF, 0xF25F4C, 0xC8C8D0, 0xA8D84A,
		0x8DA0CB, 0xD4A373};

	return (colors[id % 12]);
}

/*
** The chunk being pushed: the highest one already in B. in_b: how many of
** its numbers are in B now.
*/
static int	current_chunk(t_viz *v, int *in_b)
{
	const t_chunks	*c;
	int				cur;
	int				i;

	c = &v->r->ch;
	cur = 0;
	i = -1;
	while (++i < v->ps.b.size)
		if (c->id[v->ps.b.v[i]] > cur)
			cur = c->id[v->ps.b.v[i]];
	*in_b = 0;
	i = -1;
	while (++i < v->ps.b.size)
		*in_b += c->id[v->ps.b.v[i]] == cur;
	return (cur);
}

/*
** While pushing to B, in A: for a sliding window, the numbers it lets
** through now are bright, the others dim (in their usual color when the
** moves do not tell); for B kept in order, see
** turk_color; on the way back, back_color. Otherwise B keeps its colors.
*/
int	stack_color(t_viz *v, int rank, int in_a)
{
	const t_chunks	*c;

	c = &v->r->ch;
	if (v->r->qk.count)
		return (quick_color(v, rank, in_a));
	if (v->r->bb.passes)
		return (bubble_color(v, rank, in_a));
	if (v->r->mg.count)
		return (merge_color(v, rank, in_a));
	if (v->r->tk.count && v->index < c->end)
		return (turk_color(v, rank, in_a));
	if (v->r->tb.count && v->index > v->r->tb.start)
		return (back_color(v, rank, in_a));
	if (v->r->sel.count && v->index < c->end)
		return (select_color(v, rank, in_a));
	if (!c->window || !in_a || v->index >= c->end || c->id[rank] < 0)
		return (bar_color(v, rank));
	if (c->id[rank] <= v->ps.b.size + c->window)
		return (C_WIN);
	if (c->window_max < 0 || c->id[rank] <= v->ps.b.size + c->window_max)
		return (bar_color(v, rank));
	return (C_OUT);
}

/*
** "window: rank <= 23 + 15 = 38 goes to B", then "back to A". When the
** moves do not tell the width for sure: "23 + 18 to 19" or "18 or more".
*/
static void	draw_window(t_viz *v)
{
	const t_chunks	*c;
	char			buf[112];
	char			wide[32];

	c = &v->r->ch;
	snprintf(wide, sizeof(wide), "%d", c->window);
	if (c->window_max > c->window)
		snprintf(wide, sizeof(wide), "%d to %d", c->window, c->window_max);
	else if (c->window_max < 0)
		snprintf(wide, sizeof(wide), "%d or more", c->window);
	if (v->index >= c->end)
	{
		snprintf(buf, sizeof(buf), "sliding window (%s wide) done: back "
			"to A", wide);
		mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_TEXT, buf);
		return ;
	}
	if (c->window_max == c->window)
		snprintf(buf, sizeof(buf), "sliding window: rank <= %d + %d = %d "
			"goes to B   %d / %d in B", v->ps.b.size, c->window,
			v->ps.b.size + c->window, v->ps.b.size, v->n);
	else
		snprintf(buf, sizeof(buf), "sliding window: rank <= %d + %s goes "
			"to B   %d / %d in B", v->ps.b.size, wide, v->ps.b.size, v->n);
	mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_WIN, buf);
}

/*
** "chunk 3 / 5: push to B   12 / 20 in B", in the color of that chunk,
** then "back to A" once the first pa is played. Nothing is made up: when
** the moves show no clear chunks, it says so.
*/
void	draw_chunks(t_viz *v)
{
	const t_chunks	*c;
	char			buf[96];
	int				in_b;
	int				cur;
	int				color;

	c = &v->r->ch;
	if (c->window)
		draw_window(v);
	if (c->k == 0 && c->window == 0 && chunks_expected())
		mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_DIM,
			"chunks: not detected (no clear rank ranges in the pushes)");
	if (c->k == 0)
		return ;
	cur = current_chunk(v, &in_b);
	color = chunk_color(cur);
	snprintf(buf, sizeof(buf), "chunk %d / %d: push to B   %d / %d in B",
		cur + 1, c->k, in_b, c->size[cur]);
	if (v->index >= c->end)
	{
		color = C_TEXT;
		snprintf(buf, sizeof(buf), "%d chunks pushed: back to A", c->k);
	}
	mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, color, buf);
}
