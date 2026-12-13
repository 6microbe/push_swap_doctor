/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   program.c                                          :+:      :+:    :+:   */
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

/*
** Why arg cannot be run: it is not there at all, or it is not a program.
*/
static void	no_program(const char *arg)
{
	if (access(arg, F_OK) != 0)
		fprintf(stderr, "Error: %s does not exist. Give your project "
			"folder\n(like ../push_swap or ../ft_pushswap) or the path "
			"to push_swap\n", arg);
	else
		fprintf(stderr, "Error: cannot run %s: is it built with make? "
			"Give the path to push_swap,\nlike ../push_swap/push_swap "
			"or just your project folder\n", arg);
}

/*
** The program to run: push_swap itself, or the push_swap inside a project
** folder, whatever the folder is called (../ft_pushswap works).
** NULL, with the reason printed, when there is nothing to run.
*/
const char	*find_program(const char *arg)
{
	static char	full[4096];
	int			len;

	if (!is_folder(arg))
	{
		if (access(arg, X_OK) == 0)
			return (arg);
		no_program(arg);
		return (NULL);
	}
	len = strlen(arg);
	while (len > 1 && arg[len - 1] == '/')
		len--;
	snprintf(full, sizeof(full), "%.*s/push_swap", len, arg);
	if (access(full, X_OK) == 0 && !is_folder(full))
		return (full);
	fprintf(stderr, "Error: no push_swap in %s: build it first "
		"(make -C %s)\n", arg, arg);
	return (NULL);
}
