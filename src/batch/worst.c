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

static t_run	**sorted_runs(const t_batch *b)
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

static void	print_run(const t_run *run, int number)
{
	int	i;

	printf("  " DIM "#%-5d" RESET, number);
	if (run->status == RUN_OK && (!strcmp(run->grade, "5/5")
			|| !strcmp(run->grade, "OK") || !run->grade[0]))
		printf(GREEN "sorted " RESET "%6d ops  " GREEN "%-4s" RESET,
			run->count, run->grade);
	else if (run->status == RUN_OK)
		printf(GREEN "sorted " RESET "%6d ops  " RED "%-4s" RESET,
			run->count, run->grade);
	else
	{
		printf(RED "%-7s" RESET, "KO");
		print_problem(run);
	}
	printf(DIM "   args:");
	i = 0;
	while (i < run->n && i < 6)
		printf(" %d", run->values[i++]);
	if (run->n > 6)
		printf(" ...");
	printf(RESET "\n");
}

void	print_worst_runs(const t_batch *b)
{
	t_run	**order;
	int		i;

	order = sorted_runs(b);
	if (!order)
		return ;
	printf("\nWorst runs:\n");
	i = 0;
	while (i < b->total && i < SHOWN_RUNS)
	{
		print_run(order[i], (int)(order[i] - b->runs) + 1);
		i++;
	}
	free(order);
}

/*
** Writes the numbers of the worst run, so it can be opened in the window.
*/
int	save_worst(const t_batch *b)
{
	t_run	**order;
	int		fd;
	int		i;

	order = sorted_runs(b);
	fd = open(WORST_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (!order || fd < 0)
	{
		free(order);
		return (0);
	}
	i = -1;
	while (++i < order[0]->n)
		dprintf(fd, "%d%c", order[0]->values[i], " \n"[i == order[0]->n - 1]);
	close(fd);
	printf("\nWorst run saved in " WORST_FILE ". Watch it:\n"
		"  ARG=\"$(cat " WORST_FILE ")\"; %s $ARG | ./ps_doctor $ARG\n\n",
		b->path);
	free(order);
	return (1);
}
