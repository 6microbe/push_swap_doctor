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
#define DIM "\033[2m"
#define RESET "\033[0m"

/*
** Extra moves of the choices that were not the cheapest, each counted when
** it was made. A worse choice also changes the next ones, so the real
** total can be higher or lower: this is not what a fix would save.
*/
static void	print_extra(int extra)
{
	out("            +%d moves at the time of each choice (the total can "
		"differ)\n", extra);
}

/*
** "Turk return" line: A was kept in order while B came back, so each pa
** can be compared with the cheapest one then. Shown as not detected after
** a Turk push phase when the way back could not be judged.
*/
static void	print_back(const t_report *r)
{
	const t_turk	*t;

	t = &r->tb;
	if (t->count == 0 && (r->tk.count == 0 || r->tk.insert))
		return ;
	if (t->count == 0 && t->why == TB_TOP)
		out("Turk return not detected (top of B each time: no choice to "
			"judge)\n");
	else if (t->count == 0)
		out("Turk return not detected\n");
	else if (t->worse == 0)
		out("Turk return A kept in order: each of the %d returns was the "
			"cheapest\n", t->count);
	else
	{
		out("Turk return A kept in order: " YELLOW "%d / %d returns were "
			"not the cheapest" RESET "\n", t->worse, t->count);
		print_extra(t->extra);
	}
}

/*
** "Turk" line: B was kept in order, so each push can be compared with the
** cheapest one at that time (rotations of A and B, rr/rrr counted once).
*/
void	print_turk(const t_report *r)
{
	const t_turk	*t;

	t = &r->tk;
	if (t->insert)
		print_insert(t);
	else if (t->count && t->worse == 0)
		out("Turk        B kept in order: each of the %d pushes was the "
			"cheapest\n", t->count);
	else if (t->count)
	{
		out("Turk        B kept in order: " YELLOW "%d / %d pushes were not "
			"the cheapest" RESET "\n", t->worse, t->count);
		print_extra(t->extra);
	}
	print_back(r);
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
** "Quicksort" line: how many splits around a pivot were seen. With 2
** pivots: the 2 pivots of the first split and the recursion depth.
*/
void	print_quick(const t_report *r)
{
	const t_quick	*q;

	q = &r->qk;
	if (q->count == 0)
		return ;
	if (q->msd == 1)
		print_msd(q);
	else if (!q->two)
		out("Quicksort   %d splits around a pivot (%d of A, %d of B)\n",
			q->count, q->in_a, q->in_b);
	if (q->msd == 2)
		out("            " DIM "too few splits to tell a median pivot from "
			"the bits of the ranks\n            (radix MSD)" RESET "\n");
	if (!q->two)
		return ;
	out("Quicksort   2 pivots: %d splits into 3 zones (%d of A, %d of B), "
		"recursion depth %d\n", q->count, q->in_a, q->in_b, q->depth);
	out("            first split: rank < %d | < %d | the rest (rank 0 = "
		"smallest)\n", q->p[0].split, q->p[0].split2);
}
