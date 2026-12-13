/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   msd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

static int	high_bit(int x)
{
	int	d;

	d = 0;
	while (x >> (d + 1))
		d++;
	return (d);
}

/*
** Split of A: the pushed ranks are below the split, so it is in
** [biggest pushed + 1, smallest kept]. Split of B: the other way round.
*/
void	part_bounds(t_part *p, const t_qrun *r)
{
	p->split = r->hi_kept + 1;
	p->piv_lo = r->hi_kept + 1;
	p->piv_hi = r->lo_push;
	p->low_min = r->lo_kept;
	p->up_max = r->hi_push;
	if (p->in_a)
	{
		p->split = r->lo_kept;
		p->piv_lo = r->hi_push + 1;
		p->piv_hi = r->lo_kept;
		p->low_min = r->lo_push;
		p->up_max = r->hi_kept;
	}
}

/*
** Radix MSD splits the ranks [lo, hi] at the highest bit where lo and hi
** differ, then splits the kept side [split, hi] the same way. A split of
** A seen in the moves can be 2 of those in a row (nothing between them):
** its split must be one of that chain. Returns it, or 0.
*/
static int	a_split(const t_part *p)
{
	int	lo;
	int	b;

	lo = p->low_min;
	while (lo < p->up_max)
	{
		b = (p->up_max >> high_bit(lo ^ p->up_max)) << high_bit(lo
				^ p->up_max);
		if (b >= p->piv_lo && b <= p->piv_hi)
			return (b);
		if (b > p->piv_hi)
			return (0);
		lo = b;
	}
	return (0);
}

/*
** Split of B: s, the roundest split the moves allow (w its lowest bit),
** with its lower side (kept) from s - w or above. Its upper side is not
** checked: it can carry a few numbers pushed just before it. Returns s,
** or 0.
*/
static int	bit_split(const t_part *p)
{
	int	t;
	int	s;

	if (p->in_a)
		return (a_split(p));
	t = 30;
	while (t > 0 && ((p->piv_hi >> t) << t) < p->piv_lo)
		t--;
	s = (p->piv_hi >> t) << t;
	if (s <= 0 || p->low_min < s - (1 << t))
		return (0);
	return (s);
}

/*
** Radix MSD: a quicksort around one pivot whose splits fall on the bits
** of the ranks (a split seen in the moves can be the end of one and the
** start of the next, so a few may not). With 8 splits or more: 7 in 8 on
** bits at least (around the median, half of them at most). With fewer,
** 3 off bits make a quicksort around the median, else it cannot be told
** (msd 2). When n is a power of 2, the bits are the middles too: the same
** moves as around the median, so it is not said.
*/
void	find_msd(t_quick *q, int n)
{
	int	off;
	int	k;

	q->msd = 0;
	q->n = n;
	if (q->two || (n & (n - 1)) == 0)
		return ;
	off = 0;
	k = -1;
	while (++k < q->count)
		off += (bit_split(&q->p[k]) == 0);
	if (q->count < 8 && off < 3)
		q->msd = 2;
	if (q->count < 8 || off * 8 > q->count)
		return ;
	k = -1;
	while (++k < q->count)
		if (bit_split(&q->p[k]))
			q->p[k].split = bit_split(&q->p[k]);
	q->msd = 1;
}
