/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   seg.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

/*
** Kind of move an op makes on one stack: 's', 'r', 'R', or 0 for none.
*/
static char	kind_of(int op, int stack_b)
{
	if (op == SS || op == SA + stack_b)
		return ('s');
	if (op == RR || op == RA + stack_b)
		return ('r');
	if (op == RRR || op == RRA + stack_b)
		return ('R');
	return (0);
}

void	seg_add(t_pass *p, int op, int i)
{
	int	changed;

	if (p->seg.count == 0)
		p->seg.start = i;
	p->seg.orig[p->seg.count++] = (char)op;
	changed = apply_op(&p->ps, op);
	if (changed & 1)
		p->seg.a[p->seg.na++] = kind_of(op, 0);
	if (changed & 2)
		p->seg.b[p->seg.nb++] = kind_of(op, 1);
}
