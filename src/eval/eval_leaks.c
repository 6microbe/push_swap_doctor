/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eval_leaks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

/*
** A run that went wrong, whatever was expected. NULL when it ran fine.
*/
const char	*ran_badly(const t_exec *ex)
{
	if (ex->too_big)
		return ("prints without end");
	if (ex->timed_out)
		return ("never ends");
	if (ex->signal == 11)
		return ("crashed (segmentation fault)");
	if (ex->signal)
		return ("crashed");
	if (!ex->text || !ex->err || ex->exit_code == 127)
		return ("could not be started");
	return (NULL);
}

/*
** valgrind and its options, then av. Only the array is allocated.
*/
char	**valgrind_argv(const char *valgrind, char **av)
{
	static const char	*options[] = {"-q", "--leak-check=full",
		"--show-leak-kinds=all", "--errors-for-leak-kinds=all",
		"--error-exitcode=42", NULL};
	char				**all;
	int					n;
	int					i;

	n = 0;
	while (av[n])
		n++;
	all = malloc(sizeof(char *) * (n + 7));
	if (!all)
		return (NULL);
	all[0] = (char *)valgrind;
	i = -1;
	while (options[++i])
		all[i + 1] = (char *)options[i];
	n = -1;
	while (av[++n])
		all[i + 1 + n] = av[n];
	all[i + 1 + n] = NULL;
	return (all);
}

/*
** Reads what valgrind found. NULL when the run is clean.
*/
const char	*judge_leaks(const t_exec *ex)
{
	static const char	*found[] = {"Invalid read", "Invalid write",
		"Invalid free", "uninitialised", "definitely lost",
		"indirectly lost", "possibly lost", "still reachable", NULL};
	static const char	*say[] = {"memory error: invalid read",
		"memory error: invalid write", "memory error: invalid free",
		"memory error: uninitialised value", "leak: definitely lost",
		"leak: indirectly lost", "leak: possibly lost",
		"leak: still reachable (not freed before exit)"};
	const char			*reason;
	int					i;

	if (ex->timed_out)
		return ("no end under valgrind (slow? PS_DOCTOR_TIMEOUT=30)");
	reason = ran_badly(ex);
	if (reason)
		return (reason);
	if (ex->exit_code != 42)
		return (NULL);
	i = -1;
	while (found[++i])
		if (strstr(ex->err, found[i]))
			return (say[i]);
	return ("memory errors");
}
