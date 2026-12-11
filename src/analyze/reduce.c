/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reduce.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

/*
** Writes the net rotation `net` the short way. On a tie, keeps the original
** direction: it may pair with the other stack into rr or rrr.
*/
static int	flush(char *moves, int out, int net, int size)
{
	int		k;
	int		count;
	char	dir;

	k = ((net % size) + size) % size;
	dir = 'R';
	count = size - k;
	if (k < size - k || (k == size - k && net > 0))
	{
		dir = 'r';
		count = k;
	}
	while (count-- > 0)
		moves[out++] = dir;
	return (out);
}

/*
** Moves of one stack between two pushes: 's' swap, 'r' rotate,
** 'R' reverse rotate. Cancels sa+sa and shortens rotations, in place.
*/
int	reduce_stack(char *moves, int count, int size)
{
	int	in;
	int	out;
	int	net;

	in = 0;
	out = 0;
	net = 0;
	while (in < count)
	{
		if (moves[in] == 'r' || moves[in] == 'R')
			net += (moves[in] == 'r') - (moves[in] == 'R');
		else
		{
			out = flush(moves, out, net, size);
			net = 0;
			if (out > 0 && moves[out - 1] == 's')
				out--;
			else
				moves[out++] = 's';
		}
		in++;
	}
	return (flush(moves, out, net, size));
}

static int	single(char kind, int stack_b)
{
	if (kind == 's')
		return (SA + stack_b);
	if (kind == 'r')
		return (RA + stack_b);
	return (RRA + stack_b);
}

static int	pair(char kind)
{
	if (kind == 's')
		return (SS);
	if (kind == 'r')
		return (RR);
	return (RRR);
}

/*
** Puts A and B moves back together, using ss, rr and rrr when the heads
** match. Returns 1, or 0 on malloc failure.
*/
int	merge_stacks(t_seg *seg, t_ops *out)
{
	int	i;
	int	j;
	int	ok;

	i = 0;
	j = 0;
	ok = 1;
	while (ok && (i < seg->na || j < seg->nb))
	{
		if (i < seg->na && j < seg->nb && seg->a[i] == seg->b[j])
		{
			ok = ops_push(out, pair(seg->a[i++]));
			j++;
		}
		else if (j >= seg->nb || (i < seg->na
				&& (seg->a[i] == 's' || seg->b[j] != 's')))
			ok = ops_push(out, single(seg->a[i++], 0));
		else
			ok = ops_push(out, single(seg->b[j++], 1));
	}
	return (ok);
}
