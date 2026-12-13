/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include "ps_doctor.h"

/*
** The move that first touched a number in a run of that kind.
*/
static int	first_op(int kind, int op)
{
	if (kind == 1)
		return (op == PB || op == RA);
	return (op == PA || op == RB);
}

/*
** z[k]: how many numbers went to zone k, z[3 + k] and z[6 + k]: the
** smallest and the biggest of them.
*/
static void	zones(const t_q3 *s, int end, int *z)
{
	int	i;
	int	x;
	int	k;

	i = -1;
	while (++i < 3)
	{
		z[i] = 0;
		z[3 + i] = INT_MAX;
		z[6 + i] = -1;
	}
	i = s->r.start - 1;
	while (++i < end)
	{
		x = s->q->who[i];
		if (x < 0 || !first_op(s->r.kind, s->ops->op[i]))
			continue ;
		k = s->zone[x];
		z[k]++;
		if (x < z[3 + k])
			z[3 + k] = x;
		if (x > z[6 + k])
			z[6 + k] = x;
	}
}

/*
** One deeper than the split its numbers came from: the smallest depth
** among them, as the last pa of a deeper branch can stick to a split.
*/
static int	deepen(t_q3 *s, int end)
{
	int	depth;
	int	i;

	depth = INT_MAX;
	i = s->r.start - 1;
	while (++i < end)
		if (s->q->who[i] >= 0 && s->cnt[s->q->who[i]] < depth)
			depth = s->cnt[s->q->who[i]];
	depth++;
	i = s->r.start - 1;
	while (++i < end)
		if (s->q->who[i] >= 0)
			s->cnt[s->q->who[i]] = depth;
	if (depth > s->q->depth)
		s->q->depth = depth;
	return (depth);
}

static void	keep(t_q3 *s, int end, const int *z)
{
	t_part	*p;

	p = &s->q->p[s->q->count++];
	p->start = s->r.start;
	p->end = end;
	p->split = z[4];
	p->split2 = z[5];
	p->in_a = (s->r.kind == 1);
	p->moved = z[1] + z[0] * p->in_a + z[2] * !p->in_a;
	p->depth = deepen(s, end);
	s->q->in_a += p->in_a;
	s->q->in_b += !p->in_a;
}

/*
** Keeps the run if it is a split into 3 zones: none empty, low < mid <
** high, MIN_ZONES numbers at least, all the ranks between the smallest
** and the biggest (a segment), pushed in a mixed order.
*/
void	quick3_close(t_q3 *s, int end)
{
	int	z[9];

	if (!s->r.kind)
		return ;
	zones(s, end, z);
	if (!z[0] || !z[1] || !z[2] || z[0] + z[1] + z[2] < MIN_ZONES
		|| s->r.dir != 3 || z[6] >= z[4] || z[7] >= z[5]
		|| z[8] - z[3] + 1 != z[0] + z[1] + z[2])
		return ;
	keep(s, end, z);
}
