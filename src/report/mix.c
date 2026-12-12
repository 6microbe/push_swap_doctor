/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mix.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

#define DIM "\033[2m"
#define RESET "\033[0m"

void	count_ops(const t_ops *ops, int *counts)
{
	int	i;

	i = -1;
	while (++i < OP_COUNT)
		counts[i] = 0;
	i = -1;
	while (++i < ops->count)
		counts[(int)ops->op[i]]++;
}

/*
** "Moves  pb 384  pa 384  ra 316": what the algorithm uses, most used first.
*/
void	print_mix(const t_ops *ops)
{
	int			counts[OP_COUNT];
	int			best;
	int			i;
	const char	*gap;

	if (ops->count == 0)
		return ;
	count_ops(ops, counts);
	out("Moves       ");
	gap = "";
	while (1)
	{
		best = 0;
		i = 0;
		while (++i < OP_COUNT)
			if (counts[i] > counts[best])
				best = i;
		if (counts[best] == 0)
			break ;
		out("%s%s " DIM "%d" RESET, gap, op_name(best), counts[best]);
		gap = "  ";
		counts[best] = 0;
	}
	out("\n");
}
