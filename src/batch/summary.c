/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   summary.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include "ps_doctor.h"

#define GREEN "\033[32m"
#define RED "\033[31m"
#define PINK "\033[35m"
#define DIM "\033[2m"
#define RESET "\033[0m"

void	print_problem(const t_run *run)
{
	if (run->problem == P_IN_B)
		printf("%d number(s) still in B", run->detail);
	else if (run->problem == P_ORDER)
		printf("A out of order at position %d", run->detail);
	else if (run->problem == P_ERROR)
		printf("printed Error on a valid input");
	else if (run->problem == P_BAD_OP)
		printf("operation #%d is not a push_swap operation", run->detail);
	else if (run->problem == P_CRASH)
		printf("crashed (signal %d)", run->detail);
	else if (run->problem == P_TIMEOUT)
		printf("no end after %d s", TIMEOUT_MS / 1000);
	else if (run->problem == P_EXIT)
		printf("exited with code %d", run->detail);
	else if (run->problem == P_EXEC)
		printf("could not be started");
}

static int	count_grade(const t_batch *b, const char *g)
{
	int	i;
	int	count;

	i = -1;
	count = 0;
	while (++i < b->total)
		if (b->runs[i].status == RUN_OK && !strcmp(b->runs[i].grade, g))
			count++;
	return (count);
}

static void	print_grades(const t_batch *b)
{
	static const char	*grades[8] = {"5/5", "4/5", "3/5", "2/5", "1/5",
		"0/5", "OK", "KO"};
	int					i;
	int					count;
	int					bar;

	i = -1;
	while (++i < 8)
	{
		count = count_grade(b, grades[i]);
		if (count == 0)
			continue ;
		printf("  %-4s " GREEN, grades[i]);
		bar = count * 40 / b->total + 1;
		while (bar--)
			printf("#");
		printf(RESET " %d\n", count);
	}
}

static void	stats(const t_batch *b, int *failed, long *sum, int *max)
{
	int	i;

	*failed = 0;
	*sum = 0;
	*max = -1;
	i = -1;
	while (++i < b->total)
	{
		if (b->runs[i].status != RUN_OK)
			(*failed)++;
		else
			*sum += b->runs[i].count;
		if (b->runs[i].status == RUN_OK && b->runs[i].count > *max)
			*max = b->runs[i].count;
	}
}

/*
** Prints the totals. Returns the number of failed runs.
*/
int	print_summary(const t_batch *b)
{
	int		failed;
	long	sum;
	int		max;
	char	g[4];

	stats(b, &failed, &sum, &max);
	printf("\n" PINK "push_swap doctor: %d runs of %d numbers" RESET,
		b->total, b->size);
	if (b->all_orders)
		printf(" (every order)");
	printf("\n\n");
	if (failed)
		printf("Failed      " RED "%d" RESET
			" (one is enough to fail the evaluation)\n", failed);
	else
		printf("Failed      " GREEN "0" RESET "\n");
	if (max >= 0 && grade(b->size, max, g))
		printf("Worst run   %d operations, grade %s\n", max, g);
	else if (max >= 0)
		printf("Worst run   %d operations\n", max);
	if (b->total > failed)
		printf("Average     %ld operations\n", sum / (b->total - failed));
	printf("\nGrades:\n");
	print_grades(b);
	return (failed);
}
