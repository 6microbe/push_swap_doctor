/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   why.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/14 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "ps_doctor.h"

#define DIM "\033[2m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

/*
** Why no chunks were found, in buf, for the report and the window. Returns
** whether that is a mistake: other sorts do not push by ranges, so it is
** one only if a chunk sort was meant (too few numbers is never one).
*/
const char	*chunks_why(const t_chunks *c, char *buf, int size)
{
	if (c->pushed < c->n - 5)
	{
		snprintf(buf, size, "only %d / %d numbers went to B before the "
			"first pa", c->pushed, c->n);
		return ("chunks push almost all first: a mistake only if you meant "
			"chunks");
	}
	if (c->pushed < MIN_PUSHED)
	{
		snprintf(buf, size, "only %d numbers pushed, chunks are looked for "
			"from %d", c->pushed, MIN_PUSHED);
		return ("this is not a mistake");
	}
	snprintf(buf, size, "the pushes to B show no clear rank ranges");
	return ("a mistake only if you meant a chunk sort");
}

/*
** "Chunks not detected" line, when push_swap said it sorts by chunks (or
** --medium): why, and whether it is a mistake.
*/
void	print_no_chunks(const t_chunks *c)
{
	char		why[96];
	const char	*mistake;

	if (c->pushed < 0)
		return ;
	mistake = chunks_why(c, why, sizeof(why));
	out("Chunks      " DIM "not detected: %s,\n            %s" RESET "\n",
		why, mistake);
}

/*
** Why the way back was not judged, in one sentence for the student, and
** whether it is a mistake. TB_ORDER: only pa and rotations follow, so A
** can never be put back in order (the result is KO).
*/
void	print_back_why(int why)
{
	out("Turk return not detected: ");
	if (why == TB_TOP)
		out("your return always takes the top of B:\n            nothing "
			"to judge, this is not a mistake\n");
	else if (why == TB_RANK)
		out("your return takes B from the biggest down:\n            the "
			"order is fixed, nothing to judge, this is not a mistake\n");
	else if (why == TB_MOVE)
		out("your return also uses sa, sb, ss or pb,\n            only pa "
			"and rotations can be priced: this is not a mistake\n");
	else
		out(YELLOW "a pa put a number out of order in A" RESET ",\n       "
			"     pa and rotations cannot fix it: this is the mistake "
			"behind the KO\n");
}
