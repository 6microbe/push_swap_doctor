/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

#define YELLOW "\033[33m"
#define RESET "\033[0m"

/*
** "Turk" line: B was kept in order, so each push can be compared with the
** cheapest one at that time (rotations of A and B, rr/rrr counted once).
*/
void	print_turk(const t_report *r)
{
	const t_turk	*t;

	t = &r->tk;
	if (t->count == 0)
		return ;
	if (t->worse == 0)
	{
		out("Turk        B kept in order: each of the %d pushes was the "
			"cheapest\n", t->count);
		return ;
	}
	out("Turk        B kept in order: " YELLOW "%d / %d pushes were not the "
		"cheapest" RESET ", +%d moves\n", t->worse, t->count, t->extra);
}

/*
** "Selection" line: each pb pushed the smallest of A; the shortest way
** to bring it on top is ra or rra, whichever is fewer.
*/
void	print_select(const t_report *r)
{
	const t_sel	*s;

	s = &r->sel;
	if (s->count == 0)
		return ;
	if (s->worse == 0)
	{
		out("Selection   each pb pushed the smallest of A, the shortest "
			"way each time\n");
		return ;
	}
	out("Selection   each pb pushed the smallest of A: " YELLOW "%d / %d "
		"took the long way round" RESET ", +%d moves\n", s->worse, s->count,
		s->extra);
}

/*
** "Quicksort" line: how many splits around a pivot were seen.
*/
void	print_quick(const t_report *r)
{
	if (r->qk.count == 0)
		return ;
	out("Quicksort   %d splits around a pivot (%d of A, %d of B)\n",
		r->qk.count, r->qk.in_a, r->qk.in_b);
}
