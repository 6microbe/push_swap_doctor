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
** A quicksort splits both stacks: MIN_SPLITS splits at least, of A and of
** B. Its first pushes look like chunks of halving sizes: when it is a
** quicksort, those are not shown as chunks (unless --chunks asks).
*/
int	find_quick(const int *ranks, int n, const t_ops *ops, t_report *r)
{
	t_quick	*q;
	t_ps	ps;
	int		*seen;
	int		ok;

	q = &r->qk;
	memset(q, 0, sizeof(*q));
	if (n < MIN_TURK + 2 || r->ch.forced)
		return (1);
	q->p = malloc(sizeof(t_part) * (ops->count / 3 + 2));
	q->who = malloc(sizeof(int) * (ops->count + 1));
	seen = malloc(sizeof(int) * n);
	ok = q->p && q->who && seen && ps_init(&ps, ranks, n);
	if (ok)
	{
		memset(seen, -1, sizeof(int) * n);
		quick_scan(q, &ps, ops, seen);
		ps_free(&ps);
	}
	free(seen);
	if (ok && q->count >= MIN_SPLITS && q->in_a && q->in_b)
		chunks_free(&r->ch);
	else
		quick_free(q);
	return (1);
}
