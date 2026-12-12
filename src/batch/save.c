/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   save.c                                             :+:      :+:    :+:   */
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
** Writes the numbers of the worst run, so it can be opened in the window.
*/
int	save_worst(const t_batch *b)
{
	t_run	**order;
	int		fd;
	int		i;

	order = sorted_runs(b);
	fd = -1;
	if (order)
		fd = open(WORST_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		if (order)
			out("\nCould not write " WORST_FILE " here (no write access?)\n");
		free(order);
		return (0);
	}
	i = -1;
	while (++i < order[0]->n)
		dprintf(fd, "%d%c", order[0]->values[i], " \n"[i == order[0]->n - 1]);
	close(fd);
	out("\nWorst run saved in " WORST_FILE ". Watch it:\n"
		"  ./ps_doctor %s%s $(cat " WORST_FILE ")\n", b->path, flags_text());
	free(order);
	return (1);
}
