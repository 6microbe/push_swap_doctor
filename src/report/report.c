/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   report.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "ps_doctor.h"

#define GREEN "\033[32m"
#define RED "\033[31m"
#define PINK "\033[35m"
#define DIM "\033[2m"
#define RESET "\033[0m"
#define NO_OPS_HINT "            no operation received: did your push_swap run?\n\
            check its path, and build it with make -C ../push_swap\n"

static const char	*spot_reason(int kind)
{
	if (kind == SPOT_PAIR)
		return ("pb then pa right away (or pa then pb)");
	if (kind == SPOT_EMPTY)
		return ("push from an empty stack");
	return ("moves that cancel, go the long way, or could be rr/rrr/ss");
}

void	print_unsorted(const t_ps *ps)
{
	int	i;

	if (ps->b.size)
	{
		printf(RED "KO" RESET ": %d number(s) still in B\n", ps->b.size);
		return ;
	}
	i = 1;
	while (i < ps->a.size && ps->a.v[i - 1] < ps->a.v[i])
		i++;
	printf(RED "KO" RESET ": A is out of order at position %d\n", i + 1);
}

void	print_spots(const t_report *r)
{
	int	i;

	if (r->nspots == 0)
		return ;
	printf("\nWhere you waste moves:\n");
	i = 0;
	while (i < r->nspots && i < SHOWN_SPOTS)
	{
		printf("  " DIM "#%-6d" RESET GREEN "-%-4d" RESET "%s\n",
			r->spots[i].index + 1, r->spots[i].saved,
			spot_reason(r->spots[i].kind));
		i++;
	}
	if (r->nspots > SHOWN_SPOTS)
		printf("  " DIM "... and %d more" RESET "\n", r->nspots - SHOWN_SPOTS);
}

static void	print_waste(int n, const t_report *r)
{
	char	g[4];

	if (r->saved == 0)
	{
		printf("Wasted      " GREEN "0" RESET
			" (to go lower, the algorithm itself has to change)\n");
		return ;
	}
	printf("Wasted      " PINK "%d" RESET " moves -> %d operations",
		r->saved, r->best.count);
	if (r->sorted && grade(n, r->best.count, g))
		printf(" (grade %s)", g);
	printf("\n");
}

void	print_report(const int *ranks, int n, const t_ops *ops,
	const t_report *r)
{
	t_ps	end;
	char	g[4];

	printf("\n" PINK "push_swap doctor" RESET "\n\n");
	printf("Numbers     %d\nOperations  %d\nResult      ", n, ops->count);
	if (r->sorted)
		printf(GREEN "OK" RESET ", sorted\n");
	else if (ps_init(&end, ranks, n))
	{
		replay(&end, ops, ops->count);
		print_unsorted(&end);
		ps_free(&end);
	}
	if (!r->sorted && ops->count == 0)
		printf(DIM NO_OPS_HINT RESET);
	if (r->sorted && grade(n, ops->count, g))
		printf("Grade       %s\n", g);
	else if (r->sorted)
		printf("Grade       " DIM "only for 3, 5, 100 or 500 numbers"
			RESET "\n");
	print_waste(n, r);
	print_spots(r);
	printf("\n");
}
