/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunks_merge.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

static int	seg(const int *cut, int i)
{
	if (i == 0)
		return (cut[0]);
	return (cut[i] - cut[i - 1]);
}

/*
** Typical chunk size: the median of the pieces of MIN_CHUNK or more.
*/
static int	median_size(const int *cut, int k)
{
	int	sizes[MAX_CHUNKS + 1];
	int	count;
	int	i;

	count = 0;
	i = -1;
	while (++i < k)
		if (seg(cut, i) >= MIN_CHUNK)
			sizes[count++] = seg(cut, i);
	if (count == 0)
		return (MIN_CHUNK);
	qsort(sizes, count, sizeof(int), cmp_int);
	return (sizes[count / 2]);
}

/*
** g[2]: the typical size. g[0], g[1]: how far from it piece i ends if it
** joins the piece before it or after it (far away when there is none).
*/
static void	join_gaps(const int *cut, int k, int i, int *g)
{
	g[0] = 1 << 30;
	g[1] = 1 << 30;
	if (i > 0)
		g[0] = seg(cut, i) + seg(cut, i - 1) - g[2];
	if (i < k - 1)
		g[1] = seg(cut, i) + seg(cut, i + 1) - g[2];
	g[0] *= 1 - 2 * (g[0] < 0);
	g[1] *= 1 - 2 * (g[1] < 0);
}

/*
** Which cut to remove (piece j joins piece j + 1), or -1.
** A piece under MIN_CHUNK always joins a neighbour. A piece under half a
** typical chunk joins one only if together they make about one chunk:
** its numbers just came in order. It joins the side that fits best.
*/
static int	pick(const int *cut, int k, int med)
{
	int	g[3];
	int	best;
	int	i;

	g[2] = med;
	i = -1;
	while (++i < k && k > 1)
	{
		if (seg(cut, i) < MIN_CHUNK || seg(cut, i) * 2 < med)
		{
			join_gaps(cut, k, i, g);
			best = g[1];
			if (g[0] <= g[1])
				best = g[0];
			if (seg(cut, i) < MIN_CHUNK || best * 5 <= med)
				return (i - (g[0] <= g[1]));
		}
	}
	return (-1);
}

/*
** Joins the pieces that are not real chunks. Returns the number of chunks.
** The last point of each run (see chunk_cuts) moves with its cut.
*/
int	merge_chunks(int *cut, int k)
{
	int	med;
	int	j;

	med = median_size(cut, k);
	j = pick(cut, k, med);
	while (j >= 0)
	{
		memmove(cut + j, cut + j + 1, sizeof(int) * (k - j - 1));
		memmove(cut + MAX_CHUNKS + 1 + j, cut + MAX_CHUNKS + 2 + j,
			sizeof(int) * (k - j - 1));
		k--;
		j = pick(cut, k, med);
	}
	return (k);
}
