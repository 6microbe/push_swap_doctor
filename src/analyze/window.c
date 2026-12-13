/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

/*
** Sliding window: push the top of A when its order is at most
** (pushed so far) + w, else ra; w grows with n, like 1.5 * sqrt(n).
** The widest jump ahead, q[i] - i, is that w. It must stay small next to
** the number of pushes (a random order jumps almost all the way), and
** above MIN_WINDOW (a selection sort pushes in exact order: 0).
*/
void	find_window(t_chunks *c, const int *p, const int *q, int m)
{
	int	w;
	int	i;

	w = 0;
	i = -1;
	while (++i < m)
		if (q[i] - i > w)
			w = q[i] - i;
	if (w < MIN_WINDOW || w * 4 > m)
		return ;
	c->window = w;
	i = -1;
	while (++i < m)
		c->id[p[i]] = q[i];
}
