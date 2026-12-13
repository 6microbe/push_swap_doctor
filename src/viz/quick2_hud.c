/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick2_hud.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include "mlx.h"
#include "viz.h"

/*
** 2 pivots: during a split, its numbers in both stacks by zone: low in
** turquoise, mid in purple, high in orange; the others dim.
*/
int	quick2_color(t_viz *v, int rank, int k)
{
	const t_part	*p;

	mark_part(v, k);
	p = &v->r->qk.p[k];
	if (v->mark[rank] != k)
		return (C_OUT);
	if (rank < p->split)
		return (C_WIN);
	if (rank < p->split2)
		return (C_MID);
	return (C_HIGH);
}

/*
** Writes s at x on the HUD line in color c. Returns where the next goes.
*/
static int	put(t_viz *v, int x, int c, const char *s)
{
	mlx_string_put(v->mlx, v->win, x, HUD_Y, c, (char *)s);
	return (x + CHAR_W * ((int)strlen(s) + 1));
}

/*
** The pushes done so far in split k.
*/
static int	pushed(const t_viz *v, const t_part *p)
{
	int	done;
	int	j;

	done = 0;
	j = p->start - 1;
	while (++j < v->index)
		done += (v->ops->op[j] == PA || v->ops->op[j] == PB);
	return (done);
}

/*
** "2 pivots, split of A, depth 2:  rank < 33  < 66  the rest   7 / 22
** pushed", each zone in its color.
*/
static void	draw_zones(t_viz *v, const t_part *p)
{
	char	buf[64];
	int		x;

	snprintf(buf, sizeof(buf), "2 pivots, split of %c, depth %d:",
		"BA"[p->in_a], p->depth);
	x = put(v, HUD_X, C_TEXT, buf);
	snprintf(buf, sizeof(buf), "rank < %d", p->split);
	x = put(v, x, C_WIN, buf);
	snprintf(buf, sizeof(buf), "< %d", p->split2);
	x = put(v, x, C_MID, buf);
	x = put(v, x, C_HIGH, "the rest");
	snprintf(buf, sizeof(buf), "  %d / %d pushed", pushed(v, p), p->moved);
	put(v, x, C_TEXT, buf);
}

/*
** The 2 pivots line: the split being played, or a summary between
** splits. Returns 1 when it drew (quicksort with 2 pivots).
*/
int	draw_quick2(t_viz *v)
{
	const t_quick	*q;
	char			buf[80];
	int				k;

	q = &v->r->qk;
	if (!q->two)
		return (0);
	k = cur_part(q, v->index);
	if (k >= 0)
	{
		draw_zones(v, &q->p[k]);
		return (1);
	}
	snprintf(buf, sizeof(buf), "quicksort, 2 pivots: %d splits into 3 "
		"zones, depth %d", q->count, q->depth);
	put(v, HUD_X, C_TEXT, buf);
	return (1);
}
