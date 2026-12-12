/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   advice.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

#define PINK "\033[35m"
#define RESET "\033[0m"

/*
** Most operations allowed for the best grade, or 0 when there is no scale.
*/
static int	limit(int n)
{
	if (n == 3)
		return (3);
	if (n == 5)
		return (12);
	if (n == 100)
		return (699);
	if (n == 500)
		return (5499);
	return (0);
}

void	print_target(int n, int count)
{
	if (limit(n) == 0 || count <= limit(n))
		return ;
	if (n == 3)
		out("Target      " PINK "3" RESET " operations at most "
			"(2 are always enough)\n");
	else if (n == 5)
		out("Target      " PINK "12" RESET " operations at most\n");
	else
		out("Target      under " PINK "%d" RESET " operations for 5/5 "
			"(%d to cut)\n", limit(n) + 1, count - limit(n));
}

/*
** Radix sort only uses pb, pa and ra, and pushes each number many times.
*/
static int	looks_like_radix(int n, const t_ops *ops)
{
	int	counts[OP_COUNT];
	int	other;
	int	i;

	count_ops(ops, counts);
	other = 0;
	i = -1;
	while (++i < OP_COUNT)
		if (i != PA && i != PB && i != RA && i != RB)
			other += counts[i];
	return (other == 0 && counts[PB] > n);
}

/*
** When the moves are clean but the count is still too high for 5/5,
** says what kind of change helps.
*/
void	print_advice(int n, const t_ops *ops, const t_report *r)
{
	if (!r->sorted || (n != 100 && n != 500) || ops->count <= limit(n))
		return ;
	if (r->best.count <= limit(n))
	{
		out("Advice      cut the wasted moves below: that is enough "
			"for 5/5\n");
		return ;
	}
	if (looks_like_radix(n, ops))
		out("Advice      only pb, pa and ra: this looks like radix sort. "
			"Radix\n            makes about the same count on every input "
			"(1084 for 100,\n            6784 for 500), so 3/5 and 4/5 "
			"at best.\n");
	else
		out("Advice      too many moves, even without the wasted ones: "
			"the\n            algorithm itself has to change.\n");
	out("            For 5/5, most students push to B, then bring back "
		"each time\n            the number that costs the fewest moves, "
		"turning A and B\n            together with rr and rrr "
		"(\"cost-based\" or \"Turk\" sort).\n");
}
