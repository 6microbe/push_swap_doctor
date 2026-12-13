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
	if (c->k == 0 && chunks_expected())
		mlx_string_put(v->mlx, v->win, 160, 55, C_DIM,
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
	mlx_string_put(v->mlx, v->win, 160, 55, color, buf);
}
