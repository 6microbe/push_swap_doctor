/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   apply.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

/*
** Applies one single op (no ss, rr, rrr). Returns 1 if a stack changed.
*/
int	apply_single(t_ps *ps, int op)
{
	if (op == SA)
		return (swap_top(&ps->a));
	if (op == SB)
		return (swap_top(&ps->b));
	if (op == PA)
		return (push_top(&ps->b, &ps->a));
	if (op == PB)
		return (push_top(&ps->a, &ps->b));
	if (op == RA || op == RRA)
		return (rotate(&ps->a, op == RRA));
	if (op == RB || op == RRB)
		return (rotate(&ps->b, op == RRB));
	return (0);
}

/*
** Applies any op. Returns a bit mask: 1 if A changed, 2 if B changed.
*/
int	apply_op(t_ps *ps, int op)
{
	if (op == SS)
		return (apply_single(ps, SA) | (apply_single(ps, SB) << 1));
	if (op == RR)
		return (apply_single(ps, RA) | (apply_single(ps, RB) << 1));
	if (op == RRR)
		return (apply_single(ps, RRA) | (apply_single(ps, RRB) << 1));
	if (op == SB || op == RB || op == RRB)
		return (apply_single(ps, op) << 1);
	if (op == PA || op == PB)
		return (apply_single(ps, op) * 3);
	return (apply_single(ps, op));
}

int	is_sorted(const t_ps *ps)
{
	int	i;

	if (ps->b.size != 0)
		return (0);
	i = 1;
	while (i < ps->a.size)
	{
		if (ps->a.v[i - 1] > ps->a.v[i])
			return (0);
		i++;
	}
	return (1);
}
