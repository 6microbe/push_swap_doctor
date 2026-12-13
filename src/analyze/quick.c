/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick.c                                            :+:      :+:    :+:   */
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

void	quick_free(t_quick *q)
{
	free(q->p);
	free(q->who);
	memset(q, 0, sizeof(*q));
}

/*
** With 2 pivots (see t_q3): kept when there are MIN_SPLITS splits at
** least, of A and of B. seen, zone and cnt share one block.
*/
static int	try_two(const int *ranks, int n, const t_ops *ops, t_quick *q)
{
	t_q3	s;
	t_ps	ps;
	int		*buf;
	int		ok;

	buf = malloc(sizeof(int) * 3 * n);
	ok = buf && ps_init(&ps, ranks, n);
	if (ok)
	{
		memset(&s, 0, sizeof(s));
		memset(buf, -1, sizeof(int) * n);
		memset(buf + 2 * n, 0, sizeof(int) * n);
		s.q = q;
		s.ps = &ps;
		s.ops = ops;
		s.seen = buf;
		s.zone = buf + n;
		s.cnt = buf + 2 * n;
		quick3_scan(&s);
		ps_free(&ps);
	}
	free(buf);
	q->two = ok && q->count >= MIN_SPLITS && q->in_a && q->in_b;
	return (q->two);
}

/*
** Around one pivot (see t_part), when there are not 2.
*/
static void	try_one(const int *ranks, int n, const t_ops *ops, t_quick *q)
{
	t_ps	ps;
	int		*seen;

	q->count = 0;
	q->in_a = 0;
	q->in_b = 0;
	q->depth = 0;
	seen = malloc(sizeof(int) * n);
	if (seen && ps_init(&ps, ranks, n))
	{
		memset(seen, -1, sizeof(int) * n);
		quick_scan(q, &ps, ops, seen);
		ps_free(&ps);
	}
	free(seen);
}

/*
** A quicksort splits both stacks: MIN_SPLITS splits at least, of A and of
** B, around 2 pivots or else around one. Its first pushes look like
** chunks of shrinking sizes: when it is a quicksort, those are not shown
** as chunks (unless --chunks asks).
*/
int	find_quick(const int *ranks, int n, const t_ops *ops, t_report *r)
{
	t_quick	*q;

	q = &r->qk;
	memset(q, 0, sizeof(*q));
	if (n < MIN_TURK + 2 || r->ch.forced)
		return (1);
	q->p = malloc(sizeof(t_part) * (ops->count / 3 + 2));
	q->who = malloc(sizeof(int) * (ops->count + 1));
	if (q->p && q->who && !try_two(ranks, n, ops, q))
		try_one(ranks, n, ops, q);
	if (q->p && q->who && q->count >= MIN_SPLITS && q->in_a && q->in_b)
	{
		chunks_free(&r->ch);
		find_msd(q, n);
	}
	else
		quick_free(q);
	return (1);
}
