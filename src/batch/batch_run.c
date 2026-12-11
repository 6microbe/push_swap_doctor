/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   batch_run.c                                        :+:      :+:    :+:   */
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

/*
** Values of run k: every order of the same numbers for small sizes,
** fresh random numbers otherwise.
*/
static int	make_values(t_batch *b, int k)
{
	t_run	*run;

	run = &b->runs[k];
	run->n = b->size;
	run->values = malloc(sizeof(int) * b->size);
	if (!run->values)
		return (0);
	if (!b->all_orders || k == 0)
	{
		if (!random_values(run->values, b->size))
			return (0);
		if (b->all_orders)
			qsort(run->values, b->size, sizeof(int), cmp_int);
		return (1);
	}
	memcpy(run->values, b->runs[k - 1].values, sizeof(int) * b->size);
	return (next_order(run->values, b->size));
}

/*
** Runs the program on every input. Returns 0 if it had to stop early.
*/
int	run_all(t_batch *b)
{
	t_exec	ex;
	int		k;

	k = -1;
	while (++k < b->total && make_values(b, k))
	{
		if (!run_program(b->path, b->runs[k].values, b->size, &ex))
			ex.text = NULL;
		evaluate(&b->runs[k], &ex);
		fprintf(stderr, "\r%d / %d", k + 1, b->total);
	}
	fprintf(stderr, "\n");
	return (k == b->total);
}
