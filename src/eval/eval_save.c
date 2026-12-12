/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eval_save.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include "ps_doctor.h"

/*
** Writes the numbers of the first failed generated case, once:
** a student fixes one bug at a time, and the file is never overwritten.
** 1: saved, 0: already saved before, -1: cannot write here.
*/
static int	save_case(char **av)
{
	static int	done;
	int			fd;
	int			i;

	if (done)
		return (0);
	fd = open(EVAL_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return (-1);
	done = 1;
	i = 0;
	while (av[++i])
		dprintf(fd, "%s%c", av[i], " \n"[av[i + 1] == NULL]);
	close(fd);
	return (1);
}

/*
** How to replay a failed case. Generated numbers go in EVAL_FILE.
*/
void	print_see(const t_case *c, char **av, int leaks)
{
	const char	*args;
	const char	*sep;
	int			saved;

	args = c->args;
	if (!args && !c->count)
		args = "";
	saved = 0;
	if (!args)
		saved = save_case(av);
	if (saved > 0)
		args = "$(cat " EVAL_FILE ")";
	sep = " ";
	if (args && !*args)
		sep = "";
	if (saved < 0)
		out("      could not write " EVAL_FILE " here (no write access?)\n");
	else if (!args)
		out("      numbers not saved: only the first failure is saved\n");
	else if (leaks)
		out("      see: valgrind --leak-check=full --show-leak-kinds=all "
			"%s%s%s\n", av[0], sep, args);
	else if (!c->args && c->count)
		out("      see: ./ps_doctor %s %s\n", av[0], args);
}
