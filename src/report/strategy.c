/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strategy.c                                         :+:      :+:    :+:   */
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
** "Insertion" line: each pb took the top of A (no choice) and B turned to
** its place. More moves than the shortest turn of B: a sure waste, the
** stacks end the same.
*/
/*
** "Radix MSD" line: a quicksort whose splits fall on the bits of the
** ranks. Its first split, of all the ranks, is at the highest bit (n is
** not a power of 2 when it is said): uneven sides cost more splits.
*/
void	print_msd(const t_quick *q)
{
	int	w;

	w = 1;
	while (w * 2 < q->n)
		w *= 2;
	out("Radix MSD   O(n log n): %d splits on the bits of the ranks (%d of "
		"A, %d of B)\n", q->count, q->in_a, q->in_b);
	out("            the first split is rank < %d: " YELLOW "%d and %d "
		"numbers" RESET ", not 2 halves\n            (a split around the "
		"median makes fewer splits)\n", w, w, q->n - w);
}

/*
** "Merge" line: how many merges, and the blocks brought back on top the
** long way (size - len r instead of len rr: same result, a sure waste).
*/
void	print_merge(const t_merge *m)
{
	if (m->count == 0)
		return ;
	out("Merge       O(n log n): %d merges of 2 sorted runs, the last one of "
		"all the numbers\n", m->count);
	if (m->longway)
		out("            " YELLOW "%d block(s) came back on top the long way"
			RESET ", +%d moves\n", m->longway, m->long_extra);
	else
		out("            no block came back on top the long way\n");
}

/*
** "Bubble" line: passes, swaps, and the full turns of A without a swap
** (n ra in a row: A ends the same, a sure waste).
*/
void	print_bubble(const t_bubble *b)
{
	if (b->passes == 0)
		return ;
	out("Bubble      O(n^2): %d passes of sa and ra over A, %d swaps\n",
		b->passes, b->total);
	if (b->empty)
		out("            " YELLOW "%d full turn(s) of A without a swap" RESET
			", +%d moves (A ends the same)\n", b->empty, b->empty_moves);
	else
		out("            no full turn of A without a swap\n");
}

void	print_insert(const t_turk *t)
{
	out("Insertion   O(n^2): each pb took the top of A, B turned to its "
		"place\n");
	if (t->longway)
		out("            " YELLOW "%d / %d took more moves than the shortest "
			"turn of B" RESET ", +%d moves\n", t->longway, t->count,
			t->long_extra);
	else
		out("            B turned the shortest way each time\n");
}
