/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_cost.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

static int	max2(int x, int y)
{
	if (x > y)
		return (x);
	return (y);
}

/*
** Moves to bring A[i] and B[j] on top together, the cheapest of 4 ways:
** ra and rb (rr shared), rra and rrb (rrr shared), ra and rrb, rra and rb.
*/
int	turk_cost(int i, int j, int na, int nb)
{
	int	c[4];
	int	low;
	int	k;

	c[0] = max2(i, j);
	c[1] = max2((na - i) % na, (nb - j) % nb);
	c[2] = i + (nb - j) % nb;
	c[3] = (na - i) % na + j;
	low = c[0];
	k = 0;
	while (++k < 4)
		if (c[k] < low)
			low = c[k];
	return (low);
}

/*
** The stack goes up (A) or down (B) from top to bottom, but for one turn
** (it is rotated).
*/
int	in_order(const t_stack *s, int up)
{
	int	breaks;
	int	i;

	breaks = 0;
	i = -1;
	while (++i < s->size)
		breaks += (s->v[i] < s->v[(i + 1) % s->size]) != up;
	return (s->size < 3 || breaks <= 1);
}

/*
** Where each rank of B sits (idx), then for each rank r the biggest rank
** of B under r (in now, for a moment). Returns the biggest rank of B.
*/
static int	map_b(t_scan *s, int n)
{
	int	last;
	int	r;
	int	i;

	i = -1;
	while (++i < n)
		s->idx[i] = -1;
	i = -1;
	while (++i < s->ps.b.size)
		s->idx[s->ps.b.v[i]] = i;
	last = -1;
	r = -1;
	while (++r < n)
	{
		s->now[r] = last;
		if (s->idx[r] >= 0)
			last = r;
	}
	return (last);
}

/*
** Cost of each rank of A now: its place in B is above the biggest smaller
** rank, or above the biggest rank when none is smaller. best: the first
** cheapest from the top of A.
*/
void	price_a(t_scan *s, int n)
{
	int	top;
	int	x;
	int	t;
	int	i;

	top = map_b(s, n);
	s->low = -1;
	i = -1;
	while (++i < s->ps.a.size)
	{
		x = s->ps.a.v[i];
		t = s->now[x];
		if (t < 0)
			t = top;
		s->now[x] = turk_cost(i, s->idx[t], s->ps.a.size, s->ps.b.size);
		if (s->low < 0 || s->now[x] < s->low)
		{
			s->low = s->now[x];
			s->best = x;
		}
	}
}
