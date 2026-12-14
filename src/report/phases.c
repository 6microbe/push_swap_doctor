/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phases.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/14 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include "ps_doctor.h"

/*
** The moves from..to-1 by kind: c[0] pb, c[1] pa, c[2] rotations of A,
** c[3] of B, c[4] rr or rrr, c[5] swaps; c[6] all of them.
*/
static void	count_kinds(const t_ops *ops, int from, int to, int *c)
{
	int	op;

	memset(c, 0, sizeof(int) * 6);
	c[6] = to - from;
	while (from < to)
	{
		op = ops->op[from++];
		c[0] += (op == PB);
		c[1] += (op == PA);
		c[2] += (op == RA || op == RRA);
		c[3] += (op == RB || op == RRB);
		c[4] += (op == RR || op == RRR);
		c[5] += (op <= SS);
	}
}

static const char	*kind_name(int k, int count)
{
	static const char	*kind[12] = {"pb", "pa", "rotation of A",
		"rotation of B", "rr/rrr", "swap", "pb", "pa", "rotations of A",
		"rotations of B", "rr/rrr", "swaps"};

	return (kind[k + 6 * (count > 1)]);
}

/*
** "Phases      push to B           292  49% = 100 pb + 192 rotations of A",
** going on under the "=" past 80 columns.
*/
static void	print_phase(const char *label, const char *name, const int *c,
	int total)
{
	char		buf[48];
	const char	*sep;
	int			col;
	int			k;

	out("%-12s%-18s%5d %3d%%", label, name, c[6],
		(c[6] * 100 + total / 2) / total);
	col = 40;
	sep = " =";
	k = -1;
	while (++k < 6)
	{
		if (c[k] == 0)
			continue ;
		col += snprintf(buf, sizeof(buf), "%s %d %s", sep, c[k],
				kind_name(k, c[k]));
		if (col > 80)
		{
			out("\n%40s", "");
			col = 40 + strlen(buf);
		}
		out("%s", buf);
		sep = " +";
	}
	out("\n");
}

/*
** The phases are sure only for the sorts found that push to B, then bring
** it back: chunks, sliding window, Turk, insertion and selection, and only
** when every pb comes before every pa.
*/
static int	sure_phases(const t_ops *ops, const t_report *r, int *last)
{
	int	i;

	if (!r->sorted || !(r->ch.k || r->ch.window || r->tk.count
			|| r->tb.count || r->sel.count))
		return (0);
	last[0] = -1;
	last[1] = -1;
	i = -1;
	while (++i < ops->count)
	{
		if (ops->op[i] == PB)
			last[0] = i;
		if (ops->op[i] == PA && last[1] < 0)
			last[1] = i;
		if (ops->op[i] == PA)
			last[2] = i;
	}
	return (last[0] >= 0 && last[1] > last[0]);
}

/*
** "Phases" lines: where the moves go. Push to B: up to the last pb.
** Return to A: up to the last pa (it holds the sort of what stayed in A).
** Then the final turn of A, or other moves after the last pa.
*/
void	print_phases(const t_ops *ops, const t_report *r)
{
	int	last[3];
	int	c[7];

	if (!sure_phases(ops, r, last))
		return ;
	count_kinds(ops, 0, last[0] + 1, c);
	print_phase("Phases", "push to B", c, ops->count);
	count_kinds(ops, last[0] + 1, last[2] + 1, c);
	print_phase("", "return to A", c, ops->count);
	count_kinds(ops, last[2] + 1, ops->count, c);
	if (c[2] && c[2] == c[6])
		print_phase("", "final turn of A", c, ops->count);
	else if (last[2] + 1 < ops->count)
		print_phase("", "after the last pa", c, ops->count);
}
