/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eval.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

static void	set(t_run *run, int status, int problem, int detail)
{
	run->status = status;
	run->problem = problem;
	run->detail = detail;
}

/*
** Problems that come from how the program ran, before reading its output.
*/
int	exec_problem(t_run *run, const t_exec *ex)
{
	if (ex->too_big)
		set(run, RUN_ERROR, P_TOO_BIG, 0);
	else if (ex->timed_out)
		set(run, RUN_ERROR, P_TIMEOUT, 0);
	else if (ex->signal)
		set(run, RUN_ERROR, P_CRASH, ex->signal);
	else if (!ex->text || ex->exit_code == 127)
		set(run, RUN_ERROR, P_EXEC, 0);
	else if ((ex->err && strstr(ex->err, "Error"))
		|| !strncmp(ex->text, "Error", 5))
		set(run, RUN_ERROR, P_ERROR, 0);
	else if (ex->exit_code)
		set(run, RUN_ERROR, P_EXIT, ex->exit_code);
	else
		return (0);
	return (1);
}

static void	check_sorted(t_run *run, const int *ranks, const t_ops *ops)
{
	t_ps	ps;
	int		i;

	if (!ps_init(&ps, ranks, run->n))
		return (set(run, RUN_ERROR, P_EXEC, 0));
	replay(&ps, ops, ops->count);
	i = 1;
	while (i < ps.a.size && ps.a.v[i - 1] < ps.a.v[i])
		i++;
	if (ps.b.size)
		set(run, RUN_KO, P_IN_B, ps.b.size);
	else if (i < ps.a.size)
		set(run, RUN_KO, P_ORDER, i + 1);
	ps_free(&ps);
}

static void	check_output(t_run *run, const char *text)
{
	t_ops		ops;
	t_report	r;
	int			*ranks;
	int			bad;

	memset(&ops, 0, sizeof(ops));
	memset(&r, 0, sizeof(r));
	bad = parse_ops(text, &ops);
	ranks = to_ranks(run->values, run->n);
	if (bad > 0)
		set(run, RUN_ERROR, P_BAD_OP, bad);
	else if (bad < 0)
		set(run, RUN_ERROR, P_EXEC, 0);
	else if (ranks && analyze(ranks, run->n, &ops, &r))
		check_sorted(run, ranks, &ops);
	run->count = ops.count;
	run->wasted = r.saved;
	if (!grade(run->n, ops.count, run->grade))
		run->grade[0] = '\0';
	free(ranks);
	ops_free(&ops);
	report_free(&r);
}

/*
** Fills run from what the program printed. Frees ex->text.
*/
void	evaluate(t_run *run, t_exec *ex)
{
	set(run, RUN_OK, P_NONE, 0);
	if (!exec_problem(run, ex))
		check_output(run, ex->text);
	free(ex->text);
	free(ex->err);
	ex->text = NULL;
	ex->err = NULL;
}
