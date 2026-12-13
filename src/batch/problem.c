/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   problem.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "ps_doctor.h"

#define YELLOW "\033[33m"
#define RESET "\033[0m"

void	print_problem(const t_run *run)
{
	if (run->problem == P_IN_B)
		out("%d number(s) still in B", run->detail);
	else if (run->problem == P_ORDER)
		out("A out of order at position %d", run->detail);
	else if (run->problem == P_ERROR)
		out("printed Error on a valid input");
	else if (run->problem == P_BAD_OP)
		out("line %d of the output is not an operation", run->detail);
	else if (run->problem == P_CRASH && run->detail == 11)
		out("crashed (segmentation fault)");
	else if (run->problem == P_CRASH && run->detail == 6)
		out("crashed (abort: double free or failed assert?)");
	else if (run->problem == P_CRASH)
		out("crashed (signal %d)", run->detail);
	else if (run->problem == P_TIMEOUT)
		out("no end after %d s", timeout_s());
	else if (run->problem == P_EXIT)
		out("exited with code %d", run->detail);
	else if (run->problem == P_EXEC)
		out("could not be started");
	else if (run->problem == P_TOO_BIG)
		out("printed more than %d MB", MAX_OUTPUT >> 20);
}

/*
** What to do next, for a run that failed before its output could be read.
*/
void	print_hint(int problem)
{
	if (problem == P_CRASH)
		out("            find the line: valgrind ./push_swap <numbers>\n"
			"            or build with -g -fsanitize=address\n");
	else if (problem == P_TIMEOUT)
		out("            an endless loop, or just too slow: check the stop\n"
			"            condition of your loops (or PS_DOCTOR_TIMEOUT=30)\n");
	else if (problem == P_ERROR && options()->count)
		out("            does your push_swap know%s? These options\n"
			"            are in the new subject only\n", flags_text());
	else if (problem == P_ERROR)
		out("            your push_swap finds these numbers invalid:\n"
			"            check how it reads them (signs, big ints, spaces)\n");
	else if (problem == P_EXIT)
		out("            on a valid input push_swap should end with "
			"return (0)\n");
	else if (problem == P_EXEC)
		out("            is it built and executable? make -C ../push_swap\n");
	else if (problem == P_TOO_BIG)
		out("            it never stops printing: look for an endless loop\n");
}

/*
** Runs that sorted but did not end with 0: still OK, with a warning.
*/
void	print_exit_codes(const t_batch *b)
{
	int	count;
	int	code;
	int	i;

	count = 0;
	code = 0;
	i = -1;
	while (++i < b->total)
	{
		if (b->runs[i].status == RUN_OK && b->runs[i].exit_code)
		{
			code = b->runs[i].exit_code;
			count++;
		}
	}
	if (count)
		out("Exit code   " YELLOW "%d" RESET " run(s) sorted but ended with "
			"code %d: push_swap should\n            end with return (0)\n",
			count, code);
}
