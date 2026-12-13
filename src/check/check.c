/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "ps_doctor.h"

#define PINK "\033[35m"
#define RED "\033[31m"
#define RESET "\033[0m"

static int	report_text(int *values, int n, const t_exec *ex, int mode)
{
	t_ops		ops;
	t_report	r;
	int			*ranks;
	int			bad;

	memset(&ops, 0, sizeof(ops));
	memset(&r, 0, sizeof(r));
	bad = parse_ops(ex->text, &ops);
	if (bad)
		print_bad_line(ex->text, bad);
	ranks = to_ranks(values, n);
	if (bad == 0 && ranks && analyze(ranks, n, &ops, &r))
	{
		r.piped = mode & MODE_PIPE;
		r.exit_code = ex->exit_code;
		print_report(ranks, n, &ops, &r);
		if ((mode & MODE_WINDOW) && (r.sorted || ops.count))
			viz_open(ranks, n, &ops, &r);
	}
	else
		r.sorted = 0;
	free(ranks);
	ops_free(&ops);
	report_free(&r);
	return (!r.sorted);
}

/*
** Reads the output of push_swap from a pipe.
*/
int	check_pipe(int *values, int n, int window)
{
	t_exec	ex;
	int		code;

	if (isatty(0))
	{
		fprintf(stderr, "Give push_swap to ps_doctor: "
			"./ps_doctor ../push_swap/push_swap <numbers>\n"
			"or pipe its output: ./push_swap $ARG | ./ps_doctor $ARG\n");
		return (2);
	}
	memset(&ex, 0, sizeof(ex));
	ex.text = read_all(0);
	if (!ex.text)
		return (1);
	code = report_text(values, n, &ex, window | MODE_PIPE);
	free(ex.text);
	return (code);
}

static int	print_failure(const t_run *run, int n)
{
	out("\n" PINK "push_swap doctor" RESET "\n\n");
	out("Numbers     %d\nResult      " RED "KO" RESET ": ", n);
	print_problem(run);
	out("\n");
	print_hint(run->problem);
	out("\n");
	return (1);
}

/*
** Runs push_swap itself: a crash, an endless loop or an Error is seen.
*/
int	check_program(const char *path, int *values, int n, int window)
{
	t_exec	ex;
	t_run	run;
	int		code;

	path = find_program(path);
	if (!path)
		return (2);
	memset(&run, 0, sizeof(run));
	if (!run_program(path, values, n, &ex))
		ex.text = NULL;
	if (exec_problem(&run, &ex))
		code = print_failure(&run, n);
	else
	{
		find_strategy(path, values, n, &ex);
		code = report_text(values, n, &ex, window);
	}
	free(ex.text);
	free(ex.err);
	return (code);
}
