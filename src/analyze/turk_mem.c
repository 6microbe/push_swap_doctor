/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_mem.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <string.h>
#include "ps_doctor.h"

void	turk_free(t_turk *t)
{
	free(t->at);
	memset(t, 0, sizeof(*t));
}

/*
** One block for the six arrays of t, one for the two of s.
*/
int	turk_alloc(t_turk *t, t_scan *s, int n)
{
	t->at = malloc(sizeof(int) * 6 * n);
	s->idx = malloc(sizeof(int) * 2 * n);
	if (!t->at || !s->idx)
		return (0);
	t->pick = t->at + n;
	t->cost = t->at + 2 * n;
	t->best = t->at + 3 * n;
	t->low = t->at + 4 * n;
	t->spent = t->at + 5 * n;
	s->now = s->idx + n;
	return (1);
}

/*
** An insertion sort pushes the top of A each time (no choice), and turns
** B to bring the place of that number on top. B turned k times one way or
** size - k the other ends the same, and A only came back to that same
** top: the moves past the shortest turn of B are a sure waste.
*/
void	insertion_verdict(t_turk *t)
{
	int	k;

	t->insert = (t->chose == 0);
	k = -1;
	while (t->insert && ++k < t->count)
	{
		if (t->spent[k] > t->cost[k])
		{
			t->longway++;
			t->long_extra += t->spent[k] - t->cost[k];
		}
	}
}
