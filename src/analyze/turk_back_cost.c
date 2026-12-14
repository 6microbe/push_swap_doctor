/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_back_cost.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

/*
** Where each rank sits in A (idx), then for each rank r the smallest rank
** of A over r (in now, for a moment). Returns the smallest rank of A.
*/
static int	map_a(t_scan *s, int n)
{
	int	last;
	int	r;
	int	i;

	i = -1;
	while (++i < n)
		s->idx[i] = -1;
	i = -1;
	while (++i < s->ps.a.size)
		s->idx[s->ps.a.v[i]] = i;
	last = -1;
	r = n;
	while (--r >= 0)
	{
		s->now[r] = last;
		if (s->idx[r] >= 0)
			last = r;
	}
	return (last);
}

/*
** Cost of each rank of B now: its place in A is under the smallest bigger
** rank, or under the smallest rank when none is bigger. best: the first
** cheapest from the top of B.
*/
void	price_b(t_scan *s, int n)
{
	int	bottom;
	int	x;
	int	t;
	int	i;

	bottom = map_a(s, n);
	s->low = -1;
	i = -1;
	while (++i < s->ps.b.size)
	{
		x = s->ps.b.v[i];
		t = s->now[x];
		if (t < 0)
			t = bottom;
		s->now[x] = turk_cost(i, s->idx[t], s->ps.b.size, s->ps.a.size);
		if (s->low < 0 || s->now[x] < s->low)
		{
			s->low = s->now[x];
			s->best = x;
		}
	}
}

/*
** TB_MOVE when the way back, from the first pa, has another move than pa
** or a rotation (sa, pb...). Checked first: a pa then sa can put A back.
*/
int	back_other_move(const t_ops *ops, int i)
{
	while (i < ops->count && (ops->op[i] == PA || ops->op[i] >= RA))
		i++;
	return ((i < ops->count) * TB_MOVE);
}
