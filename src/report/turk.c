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
