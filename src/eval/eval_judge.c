/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eval_judge.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

static const char	*judge_error(const t_exec *ex)
{
	if (!strncmp(ex->text, "Error", 5))
		return ("printed Error on stdout: it goes on stderr, "
			"write(2, \"Error\\n\", 6)");
	if (ex->text[0])
		return ("printed operations: should print Error on stderr");
	if (!strcmp(ex->err, "Error\n"))
		return (NULL);
	if (strstr(ex->err, "Error"))
		return ("stderr must be exactly \"Error\" and a new line");
	return ("printed nothing: should print Error on stderr");
}

static const char	*judge_nothing(const t_exec *ex)
{
	if (ex->text[0])
		return ("printed something on stdout: should print nothing");
	if (options()->bench && strstr(ex->err, "Error"))
		return ("printed Error: should print nothing");
	if (ex->err[0] && !options()->bench)
		return ("printed something on stderr: should print nothing");
	return (NULL);
}

static const char	*sorted_reason(const t_run *run)
{
	if (run->status == RUN_OK && run->exit_code)
		return ("exit code is not 0 on a valid input");
	if (run->status == RUN_OK)
		return (NULL);
	if (run->problem == P_IN_B)
		return ("not sorted: numbers left in B");
	if (run->problem == P_ORDER)
		return ("not sorted");
	if (run->problem == P_ERROR)
		return ("printed Error on a valid input");
	if (run->problem == P_BAD_OP)
		return ("a line of the output is not an operation");
	if (run->problem == P_EXIT)
		return ("exit code is not 0 on a valid input");
	return ("failed");
}

static const char	*judge_sorted(char **av, t_exec *ex)
{
	t_run		run;
	int			*values;
	int			n;
	const char	*reason;

	memset(&run, 0, sizeof(run));
	n = 0;
	while (av[n + 1])
		n++;
	run.n = parse_numbers(n, av + 1, &values);
	if (run.n < 0)
		return ("could not read the test numbers");
	run.values = values;
	evaluate(&run, ex);
	reason = sorted_reason(&run);
	free(values);
	return (reason);
}

/*
** --bench writes on stderr on purpose: then only Error counts there.
** The numbers come after the push_swap options in av.
**
** Why the run of case c is wrong, or NULL when it is right.
*/
const char	*judge_case(const t_case *c, char **av, t_exec *ex)
{
	const char	*reason;

	reason = ran_badly(ex);
	if (reason)
		return (reason);
	if (c->expect == E_ERROR)
		return (judge_error(ex));
	if (c->expect == E_NOTHING)
		return (judge_nothing(ex));
	return (judge_sorted(av + options()->count, ex));
}
