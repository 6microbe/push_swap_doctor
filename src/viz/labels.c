/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   labels.c                                           :+:      :+:    :+:   */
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
** Pass of a radix sort at the current move: each pass ends with the pa
** that bring B back. Pass k looks at bit k. -1 when it is not a plain
** radix: when B is sorted on the next bit too (rb), pa and rb mix on the
** way back, so the passes cannot be counted that way.
*/
int	radix_bit(t_viz *v)
{
	int	bit;
	int	k;

	if (v->radix != 1)
		return (-1);
	bit = 0;
	k = 0;
	while (++k < v->index)
		if (v->ops->op[k - 1] == PA && v->ops->op[k] != PA)
			bit++;
	if (bit >= v->bits)
		return (-1);
	return (bit);
}

/*
** "12  01100": the rank (0 = smallest), then in binary for a radix sort.
** The bit the radix looks at stands out, in yellow on a dark box.
*/
static void	put_label(t_viz *v, int *xy, int rank, int color)
{
	char	buf[48];
	int		i;
	int		x;

	if (!v->radix)
		snprintf(buf, sizeof(buf), "%d", rank);
	else
		snprintf(buf, sizeof(buf), "%-*d", v->bits + 2, rank);
	x = 0;
	while (buf[x])
		x++;
	i = v->bits;
	while (v->radix && i-- > 0)
		buf[x++] = '0' + ((rank >> i) & 1);
	buf[x] = '\0';
	mlx_string_put(v->mlx, v->win, xy[0], xy[1], color, buf);
	if (v->bit < 0)
		return ;
	buf[0] = '0' + ((rank >> v->bit) & 1);
	buf[1] = '\0';
	mlx_string_put(v->mlx, v->win, xy[0] + CHAR_W * (2 * v->bits + 1
			- v->bit), xy[1], C_BIT, buf);
}

static void	bit_box(t_viz *v, int *xy)
{
	int	box[4];

	if (v->bit < 0)
		return ;
	box[0] = xy[0] + CHAR_W * (2 * v->bits + 1 - v->bit) - 2;
	box[1] = xy[1] - 11;
	box[2] = CHAR_W + 4;
	box[3] = 14;
	fill_rect(v, box, BG);
}

/*
** text 0: the dark boxes, in the image. text 1: the labels, on top of it.
** Dark text on the light bars, when it fits inside.
*/
static void	label_stack(t_viz *v, const t_stack *s, int left, int text)
{
	int	xy[2];
	int	color;
	int	i;

	i = -1;
	while (++i < s->size)
	{
		xy[0] = left + 6;
		xy[1] = TOP + i * v->area_h / v->n + v->area_h / v->n / 2 + 5;
		color = C_TEXT;
		if ((s->v[i] + 1) * v->half_w / v->n > CHAR_W * (2 * v->bits + 4))
			color = text_on_bar(v, s->v[i], s == &v->ps.a);
		if (!text)
			bit_box(v, xy);
		else
			put_label(v, xy, s->v[i], color);
	}
}

/*
** Each bar shows its number when there is room: LABEL_MAX numbers at
** most, and LABEL_ROOM pixels per bar.
*/
void	draw_labels(t_viz *v, int text)
{
	if (v->n > LABEL_MAX || v->area_h / v->n < LABEL_ROOM)
		return ;
	v->bit = radix_bit(v);
	label_stack(v, &v->ps.a, 13, text);
	label_stack(v, &v->ps.b, 13 + v->half_w + 14, text);
}
