/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   batch.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "ps_doctor.h"

static int	fail(const char *message, const char *detail)
{
	fprintf(stderr, message, detail);
	return (0);
}

static int	settings(int argc, char **argv, t_batch *b)
{
	memset(b, 0, sizeof(*b));
	if (argc < 2 || argc > 3)
		return (fail("Usage: ./ps_doctor --batch ./push_swap <size> [runs]"
				"%s\n", ""));
	b->total = 50;
	if (!parse_count(argv[1], &b->size)
		|| (argc == 3 && !parse_count(argv[2], &b->total))
		|| b->size > 1000 || b->total > 1000)
		return (fail("Error: size and runs must be numbers from 1 to 1000"
				"%s\n", ""));
	b->path = find_program(argv[0]);
	if (!b->path)
		return (0);
	b->all_orders = b->size <= 5;
	if (b->all_orders)
		b->total = count_orders(b->size);
	return (1);
}

/*
** The grades of each run need the scale first: one short run with --bench
** tells an old push_swap (Error) from a new one.
*/
static void	pick_scale(const char *path)
{
	static const int	values[3] = {2, 3, 1};
	t_exec				b;

	if (options()->old_scale)
		return ;
	probe_scale(path, values, 3, &b);
	free(b.text);
	free(b.err);
}

static void	free_runs(t_batch *b)
{
	int	i;

	i = 0;
	while (b->runs && i < b->total)
		free(b->runs[i++].values);
	free(b->runs);
}

/*
** ./ps_doctor --batch ./push_swap <size> [runs]
*/
int	batch_main(int argc, char **argv)
{
	t_batch	b;
	int		failed;

	if (!settings(argc, argv, &b))
		return (2);
	pick_scale(b.path);
	b.runs = calloc(b.total, sizeof(t_run));
	failed = 2;
	if (b.runs && run_all(&b))
	{
		failed = print_summary(&b) > 0;
		print_worst_runs(&b);
		save_worst(&b);
		out("\nAlso check errors and leaks, like the evaluation:\n"
			"  ./ps_doctor --eval %s%s\n\n", b.path, flags_text());
	}
	free_runs(&b);
	return (failed);
}
