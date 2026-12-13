/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   merge_close.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <string.h>
#include "ps_doctor.h"

void	merge_free(t_merge *m)
{
	free(m->start);
	memset(m, 0, sizeof(*m));
	m->cur[0] = -1;
}

/*
** One block for the six arrays.
*/
int	merge_alloc(t_merge *m, int cap)
{
	m->cap = cap;
	m->start = malloc(sizeof(int) * 6 * cap);
	if (!m->start)
		return (0);
	m->end = m->start + cap;
	m->same = m->start + 2 * cap;
	m->other = m->start + 3 * cap;
	m->stack = m->start + 4 * cap;
	m->clear = m->start + 5 * cap;
	return (1);
}

/*
** After a merge of len numbers on a stack of size, the block is at the
** bottom: size - len r in a row bring it back on top, like len rr. When
** that is longer, the difference is a sure waste.
*/
static void	way_back(t_merge *m, const t_ops *ops, int i, int *sl)
{
	int	k;

	if (sl[0] - sl[1] <= sl[1])
		return ;
	k = 0;
	while (i + k < ops->count && ops->op[i + k] == RA + m->cur[0])
		k++;
	if (k < sl[0] - sl[1])
		return ;
	m->longway++;
	m->long_extra += sl[0] - 2 * sl[1];
}

/*
** Ends the merge being read, at move i. Kept when both runs gave numbers.
*/
void	merge_close(t_merge *m, const t_ps *ps, const t_ops *ops, int i)
{
	int	sl[2];
	int	k;

	if (m->cur[0] >= 0 && m->cur[3] && m->cur[4] && m->count < m->cap)
	{
		k = m->count++;
		m->start[k] = m->cur[1];
		m->end[k] = i - 1;
		m->same[k] = m->cur[3];
		m->other[k] = m->cur[4];
		m->stack[k] = m->cur[0];
		m->clear[k] = (m->cur[1] == 0 || ops->op[m->cur[1] - 1]
				!= RA + m->cur[0]) && (i >= ops->count
				|| ops->op[i] != RA + m->cur[0]);
		m->whole = (m->cur[3] + m->cur[4] == ps->a.size + ps->b.size);
		sl[0] = ps->a.size;
		if (m->cur[0])
			sl[0] = ps->b.size;
		sl[1] = m->cur[3] + m->cur[4];
		way_back(m, ops, i, sl);
	}
	m->cur[0] = -1;
}
