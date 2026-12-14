/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/14 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

/*
** Means of 30 runs of the fake push_swap of tests/, rounded to 5, measured
** by tests/bench_refs.sh (run_all.sh checks them). At 100, then 500: the
** chunk counts within 3% of the best mean, their means, then the sliding
** window, Turk (B kept in order), Turk (back by cost), insertion,
** selection, bubble, quicksort, 2 pivots, merge sort and radix MSD.
*/
static int	ref(int n, int k)
{
	static const int	t[2][14] = {{5, 8, 745, 765, 580, 555, 570, 1450,
		1485, 11045, 720, 735, 1675, 755}, {10, 16, 7265, 7460, 5045, 5100,
		4550, 31810, 32025, 299830, 5245, 4890, 11910, 5280}};

	return (t[n == 500][k]);
}

/*
** One benchmark, by letter: c chunks, t Turk, else one of "wisbq2md".
*/
static void	print_ref(char e, int n)
{
	static const char	*name[8] = {"sliding window", "insertion",
		"selection", "bubble", "quicksort", "2 pivots", "merge sort",
		"radix MSD"};
	int					k;

	if (e == 'c')
		out("%d-%d chunks %d-%d", ref(n, 0), ref(n, 1), ref(n, 2),
			ref(n, 3));
	else if (e == 't' && ref(n, 5) < ref(n, 6))
		out("Turk %d-%d", ref(n, 5), ref(n, 6));
	else if (e == 't')
		out("Turk %d-%d", ref(n, 6), ref(n, 5));
	else
	{
		k = strchr("wisbq2md", e) - "wisbq2md";
		out("%s ~%d", name[k], ref(n, 4 + k + 2 * (k > 0)));
	}
}

/*
** The sort found, then what does better: one letter each (see print_ref).
*/
static const char	*refs_of(const t_report *r)
{
	if (r->tk.insert)
		return ("ict");
	if (r->tk.count || r->tb.count)
		return ("wt");
	if (r->sel.count)
		return ("sct");
	if (r->bb.passes)
		return ("bct");
	if (r->mg.count)
		return ("mqt");
	if (r->qk.count && r->qk.msd == 1)
		return ("dqt");
	if (r->qk.count)
		return ("q2t");
	if (r->ch.window)
		return ("wt");
	if (r->ch.k)
		return ("cwt");
	return ("");
}

/*
** "Benchmarks" line, after the sort found, at 100 and 500 numbers only:
** what simple versions of it and of better sorts make. Numbers only.
*/
void	print_bench(int n, const t_report *r)
{
	const char	*e;

	e = refs_of(r);
	if ((n != 100 && n != 500) || !*e)
		return ;
	out("Benchmarks  on %d numbers (30 runs of the test sorts, see README):"
		"\n            ", n);
	while (*e)
	{
		print_ref(*e, n);
		if (*++e)
			out(", ");
	}
	out("\n");
}
