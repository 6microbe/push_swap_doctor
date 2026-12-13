/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunks_cut.c                                       :+:      :+:    :+:   */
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
** run: {first and last point of the current run of clean cuts, chunks}.
** A run means numbers pushed in exact order: any of its points is a fair
** cut. cut[j] keeps the first one, last[j] the last one.
*/
static void	clean_point(int *cut, int *run, int i, int clean)
{
	if (!clean && run[0] > 0 && run[2] < MAX_CHUNKS)
	{
		cut[MAX_CHUNKS + 1 + run[2]] = run[1];
		cut[run[2]++] = run[0];
	}
	if (!clean)
		run[0] = -1;
	else if (run[0] < 0)
		run[0] = i;
	if (clean)
		run[1] = i;
}

/*
** How round a number is: chunk bounds are often 25 %, n / 5, 50...
*/
static int	round_score(int x)
{
	static const int	steps[] = {100, 50, 25, 10, 5, 2};
	int					i;

	i = 0;
	while (i < 6 && x % steps[i])
		i++;
	return (6 - i);
}

/*
** Picks the cut inside run [first, last]: the even split when it is in,
** else the roundest point, else the first one.
*/
static int	in_run(int first, int last, int even)
{
	int	best;

	if (even >= first && even <= last)
		return (even);
	best = first;
	while (++first <= last)
		if (round_score(first) > round_score(best))
			best = first;
	return (best);
}

static int	finish_cuts(int *cut, int *run, int m)
{
	int	j;

	clean_point(cut, run, m + 1, 0);
	if (run[2] == 0 || cut[run[2] - 1] != m)
	{
		run[2] -= run[2] == MAX_CHUNKS;
		cut[run[2]] = m;
		cut[MAX_CHUNKS + 1 + run[2]++] = m;
	}
	run[2] = merge_chunks(cut, run[2]);
	j = -1;
	while (++j < run[2] - 1)
		cut[j] = in_run(cut[j], cut[MAX_CHUNKS + 1 + j],
				(long)m * (j + 1) / run[2]);
	return (run[2]);
}

/*
** q: the order (0 = smallest) of each number pushed to B, in push order.
** After i pushes, when B holds exactly the i smallest numbers (no hole
** below i), a chunk can end there: that is a clean cut.
** cut needs 2 * (MAX_CHUNKS + 1) ints. Returns the number of chunks:
** chunk j holds the orders [cut[j - 1], cut[j]).
*/
int	chunk_cuts(const int *q, int m, int *cut)
{
	char	*seen;
	int		below;
	int		i;
	int		run[3];

	seen = calloc(m + 1, 1);
	if (!seen)
		return (0);
	below = 0;
	run[0] = -1;
	run[2] = 0;
	i = 0;
	while (++i <= m)
	{
		below += seen[i - 1];
		seen[q[i - 1]] = 1;
		below += q[i - 1] < i;
		clean_point(cut, run, i, below == i);
	}
	free(seen);
	return (finish_cuts(cut, run, m));
}
