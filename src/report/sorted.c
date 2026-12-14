/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorted.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

#define GREEN "\033[32m"
#define PINK "\033[35m"
#define DIM "\033[2m"
#define RESET "\033[0m"

static void	print_waste(int n, const t_report *r)
{
	char	g[GRADE_LEN];

	if (r->saved == 0)
	{
		out("Wasted      " GREEN "0" RESET "\n");
		return ;
	}
	out("Wasted      " PINK "%d" RESET " moves -> %d operations",
		r->saved, r->best.count);
	if (r->sorted && grade(n, r->best.count, g))
		out(" (grade %s)", g);
	out("\n");
}

/*
** The part of the report for a sorted result: grade, goal, wasted moves.
*/
void	print_sorted(int n, const t_ops *ops, const t_report *r)
{
	char	g[GRADE_LEN];

	if (grade(n, ops->count, g) && (n == 100 || n == 500))
		out("Grade       %s" DIM "   (%s)" RESET "\n", g, scale_text());
	else if (n == 3 || n == 5)
		out("Grade       %s\n", g);
	else
		out("Grade       " DIM "only for 3, 5, 100 or 500 numbers"
			RESET "\n");
	print_target(n, ops->count);
	print_waste(n, r);
	print_advice(n, ops, r);
	print_spots(r);
}
