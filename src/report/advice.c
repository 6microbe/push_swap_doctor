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
	const char	*name;
	int			target;

	if (limit(n) == 0 || count <= limit(n))
		return ;
	if (n == 3)
		out("Target      " PINK "3" RESET " operations at most "
			"(2 are always enough)\n");
	if (n == 5)
		out("Target      " PINK "12" RESET " operations at most\n");
	if (n == 3 || n == 5)
		return ;
	target = next_target(n, count, &name);
	out("Target      under " PINK "%d" RESET " operations for %s "
		"(%d to cut)", target, name, count - target + 1);
	if (target != limit(n) + 1)
		out(", %d for %s", limit(n) + 1, top_grade());
	out("\n");
}

/*
** Radix sort only uses pb, pa and ra (rb too when B is sorted on the next
** bit), and pushes each number many times. Returns 2 when rb was played.
** A merge sort can use only those too: callers skip it when one is seen.
*/
int	looks_like_radix(int n, const t_ops *ops)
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
	if (other || counts[PB] <= n)
		return (0);
	return (1 + (counts[RB] > 0));
}

/*
** The fixed counts (1084, 6784) are those of the plain radix only: one
** that also sorts B on the next bit makes fewer, and not always as many.
*/
static void	print_radix(int kind)
{
	if (kind == 1 && options()->old_scale)
		out("Advice      only pb, pa and ra: this looks like radix sort. "
			"Radix\n            makes about the same count on every input "
			"(1084 for 100,\n            6784 for 500), so 3/5 and 4/5 "
			"at best.\n");
	else if (kind == 1)
		out("Advice      only pb, pa and ra: this looks like radix sort. "
			"Radix\n            makes about the same count on every input "
			"(1084 for 100,\n            6784 for 500), so good, never "
			"excellent.\n");
	else
		out("Advice      only pb, pa, ra and rb: this looks like radix sort,"
			"\n            with B sorted on the next bit too.\n");
}

/*
** When the moves are clean but the count is still too high for the top grade,
** says what kind of change helps.
*/
void	print_advice(int n, const t_ops *ops, const t_report *r)
{
	if (!r->sorted || (n != 100 && n != 500) || ops->count <= limit(n))
		return ;
	if (r->best.count <= limit(n))
	{
		out("Advice      cut the wasted moves below: that is enough "
			"for %s\n", top_grade());
		return ;
	}
	if (!r->mg.count && looks_like_radix(n, ops))
		print_radix(looks_like_radix(n, ops));
	else
		out("Advice      too many moves, even without the wasted ones: "
			"the\n            algorithm itself has to change.\n");
	out("            For %s, most students push to B, then bring back "
		"each time\n            the number that costs the fewest moves, "
		"turning A and B\n            together with rr and rrr "
		"(\"cost-based\" or \"Turk\" sort).\n", top_grade());
}
