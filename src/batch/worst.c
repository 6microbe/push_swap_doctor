/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   worst.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "ps_doctor.h"

#define RED "\033[31m"
#define GREEN "\033[32m"
#define DIM "\033[2m"
#define PINK "\033[35m"
#define RESET "\033[0m"

/*
** Worst first: errors, then KO, then the most operations.
*/
static int	cmp_runs(const void *x, const void *y)
{
	const t_run	*a;
	const t_run	*b;

	a = *((t_run **)x);
	b = *((t_run **)y);
	if (a->status != b->status)
		return (b->status - a->status);
	return (b->count - a->count);
}

t_run	**sorted_runs(const t_batch *b)
{
	t_run	**order;
	int		i;

	order = malloc(sizeof(t_run *) * b->total);
	if (!order)
		return (NULL);
	i = -1;
	while (++i < b->total)
		order[i] = &b->runs[i];
	qsort(order, b->total, sizeof(t_run *), cmp_runs);
	return (order);
}

static void	print_status(const t_run *run)
{
	const char	*color;

	color = RED;
	if (!strcmp(run->grade, top_grade()) || !strcmp(run->grade, "OK")
		|| !run->grade[0])
		color = GREEN;
	if (run->status != RUN_OK)
	{
		out(RED "%-7s" RESET, "KO");
		print_problem(run);
		return ;
	}
	out(GREEN "sorted " RESET "%6d ops  %s%-9s" RESET, run->count, color,
		run->grade);
	if (run->wasted > 0)
		out(PINK "%5d wasted" RESET, run->wasted);
	else
		out("%12s", "");
}

static void	print_run(const t_run *run, int number)
{
	int	i;

	out("  " DIM "#%-5d" RESET, number);
	print_status(run);
	out(DIM "   args:");
	i = 0;
	while (i < run->n && i < 6)
		out(" %d", run->values[i++]);
	if (run->n > 6)
		out(" ...");
	out(RESET "\n");
}

void	print_worst_runs(const t_batch *b)
{
	t_run	**order;
	int		i;

	order = sorted_runs(b);
	if (!order)
		return ;
	out("\nWorst runs:\n");
	i = 0;
	while (i < b->total && i < SHOWN_RUNS)
	{
		print_run(order[i], (int)(order[i] - b->runs) + 1);
		i++;
	}
	free(order);
}
