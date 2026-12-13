/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insert_hud.c                                       :+:      :+:    :+:   */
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
** The moves before the pb k, when they are all the same move: that move,
** else NULL.
*/
static const char	*one_move(const t_viz *v, const t_turk *t, int k)
{
	int	i;

	i = t->at[k] - t->spent[k];
	while (++i < t->at[k])
		if (v->ops->op[i] != v->ops->op[i - 1])
			return (NULL);
	return (op_name(v->ops->op[t->at[k] - 1]));
}

/*
** "insertion: rank 12 into B, 3 x rb = the shortest turn" for the pb k,
** then the summary once every number is in B.
*/
static void	insert_text(const t_viz *v, const t_turk *t, int k, char *buf)
{
	if (k < 0)
		snprintf(buf, 112, "insertion done: %d / %d took more moves "
			"than the shortest turn of B (+%d)", t->longway, t->count,
			t->long_extra);
	else if (t->spent[k] == 0)
		snprintf(buf, 112, "insertion: rank %d into B, no turn "
			"needed", t->pick[k]);
	else if (t->spent[k] == t->cost[k] && one_move(v, t, k))
		snprintf(buf, 112, "insertion: rank %d into B, %d x %s = "
			"the shortest turn", t->pick[k], t->spent[k], one_move(v, t, k));
	else
		snprintf(buf, 112, "insertion: rank %d into B, %d moves   "
			"shortest turn of B: %d", t->pick[k], t->spent[k], t->cost[k]);
}

/*
** The insertion line, with where the number lands. Returns 1 when it
** drew.
*/
int	draw_insert(t_viz *v)
{
	const t_turk	*t;
	char			buf[112];
	int				k;

	t = &v->r->tk;
	if (!t->insert)
		return (0);
	k = turk_next(t, v->index);
	insert_text(v, t, k, buf);
	if (k >= 0)
		mlx_string_put(v->mlx, v->win, 20 + v->half_w + 84, LABEL_Y, C_DIM,
			"white: where it lands");
	mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_BIT, buf);
	return (1);
}
