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

/*
** One bar per grade seen, in the order of the scale in use (new, old).
*/
static void	print_grades(const t_batch *b)
{
	static const char	*lists[2][9] = {{"excellent", "good", "pass",
		"fail", "OK", "KO", NULL}, {"5/5", "4/5", "3/5", "2/5", "1/5", "0/5",
		"OK", "KO", NULL}};
	int					i;
	int					count;
	int					bar;
	const char			*g;

	i = -1;
	while (lists[options()->old_scale][++i])
	{
		g = lists[options()->old_scale][i];
		count = count_grade(b, g);
		if (count == 0)
			continue ;
		out("  %-9s " GREEN, g);
		bar = count * 40 / b->total + 1;
		while (bar--)
			out("#");
		out(RESET " %d\n", count);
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
static void	print_title(const t_batch *b, int failed)
{
	out("\n" PINK "push_swap doctor: %d runs of %d numbers" RESET,
		b->total, b->size);
	if (b->all_orders)
		out(" (every order)");
	out("\n\n");
	print_strategy();
	if (failed)
		out("Failed      " RED "%d" RESET
			" (one is enough to fail the evaluation)\n", failed);
	else
		out("Failed      " GREEN "0" RESET "\n");
	print_exit_codes(b);
}

int	print_summary(const t_batch *b)
{
	int		failed;
	long	sum;
	int		max;
	char	g[GRADE_LEN];

	stats(b, &failed, &sum, &max);
	print_title(b, failed);
	if (max >= 0 && grade(b->size, max, g))
		out("Worst run   %d operations, grade %s\n", max, g);
	else if (max >= 0)
		out("Worst run   %d operations\n", max);
	if (b->total > failed)
		out("Average     %ld operations\n", sum / (b->total - failed));
	if (max >= 0)
		print_target(b->size, max);
	if (grade(b->size, 0, g))
	{
		if (b->size == 100 || b->size == 500)
			out("\nGrades (%s):\n", scale_text());
		else
			out("\nGrades:\n");
		print_grades(b);
	}
	return (failed);
}
