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
#define YELLOW "\033[33m"
#define DIM "\033[2m"
#define RESET "\033[0m"
#define NO_OPS_HINT "            no operation received: did push_swap crash or print\n\
            Error? See why: ./ps_doctor ../push_swap/push_swap <numbers>\n"

#define PIPE_HINT "            did push_swap crash? A pipe hides it. See:\n\
            ./ps_doctor ../push_swap/push_swap <numbers>\n"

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
		out(RED "KO" RESET ": %d number(s) still in B\n", ps->b.size);
		return ;
	}
	i = 1;
	while (i < ps->a.size && ps->a.v[i - 1] < ps->a.v[i])
		i++;
	out(RED "KO" RESET ": A is out of order at position %d\n", i + 1);
}

void	print_spots(const t_report *r)
{
	int	i;

	if (r->nspots == 0)
		return ;
	out("\nWhere you waste moves:\n");
	i = 0;
	while (i < r->nspots && i < SHOWN_SPOTS)
	{
		out("  " DIM "#%-6d" RESET GREEN "-%-5d" RESET " ",
			r->spots[i].index + 1, r->spots[i].saved);
		if (r->spots[i].kind == SPOT_PAIR && r->spots[i].saved > 2)
			out("pb then pa right away, %d times in a row\n",
				r->spots[i].saved / 2);
		else
			out("%s\n", spot_reason(r->spots[i].kind));
		i++;
	}
	if (r->nspots > SHOWN_SPOTS)
		out("  " DIM "... and %d more" RESET "\n", r->nspots - SHOWN_SPOTS);
}

/*
** Under "Result": why it may have failed, and an exit code that is not 0
** (sorted or not: on a valid input push_swap should return 0).
*/
static void	print_after_result(const t_ops *ops, const t_report *r)
{
	if (!r->sorted && ops->count == 0 && r->piped)
		out(DIM NO_OPS_HINT RESET);
	else if (!r->sorted && ops->count == 0)
		out(DIM "            push_swap printed nothing\n" RESET);
	else if (!r->sorted && r->piped)
		out(DIM PIPE_HINT RESET);
	if (r->exit_code)
		out("Exit code   " YELLOW "%d" RESET ": on a valid input push_swap "
			"should end with return (0)\n", r->exit_code);
}

void	print_report(const int *ranks, int n, const t_ops *ops,
	const t_report *r)
{
	t_ps	end;

	out("\n" PINK "push_swap doctor" RESET "\n\n");
	out("Numbers     %d\nOperations  %d\n", n, ops->count);
	print_mix(ops);
	print_strategy();
	print_chunks(r);
	print_bench(n, r);
	print_phases(ops, r);
	out("Result      ");
	if (r->sorted)
		out(GREEN "OK" RESET ", sorted\n");
	else if (ps_init(&end, ranks, n))
	{
		replay(&end, ops, ops->count);
		print_unsorted(&end);
		ps_free(&end);
	}
	print_after_result(ops, r);
	if (r->sorted)
		print_sorted(n, ops, r);
	out("\n");
}
