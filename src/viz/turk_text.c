/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_text.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/14 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "viz.h"

/*
** "s" for a plural, "" for 1.
*/
static const char	*plural(int n)
{
	return (&"s"[n == 1]);
}

/*
** The Turk line in buf (112 bytes), on the way to B, or back (back = 1):
** the push k and what it cost, or the summary once k < 0 (all pushed).
*/
void	turk_text(char *buf, const t_turk *t, int k, int back)
{
	const char	*op;
	const char	*many;

	op = &"pb\0pa"[3 * back];
	many = &"pushes\0returns"[7 * back];
	if (k < 0 && t->worse == 0)
		snprintf(buf, 112, "%s in order: each of the %d %s was the cheapest",
			&"B\0A"[2 * back], t->count, many);
	else if (k < 0)
		snprintf(buf, 112, "%s in order: %d / %d %s were not the cheapest, "
			"+%d move%s at the time of each choice", &"B\0A"[2 * back],
			t->worse, t->count, many, t->extra, plural(t->extra));
	else if (t->cost[k] > t->low[k])
		snprintf(buf, 112, "next %s: rank %d, %d move%s   cheaper: rank %d, "
			"%d move%s", op, t->pick[k], t->cost[k], plural(t->cost[k]),
			t->best[k], t->low[k], plural(t->low[k]));
	else
		snprintf(buf, 112, "next %s: rank %d, %d move%s = the cheapest", op,
			t->pick[k], t->cost[k], plural(t->cost[k]));
}
