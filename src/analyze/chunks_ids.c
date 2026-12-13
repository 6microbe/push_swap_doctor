/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunks_ids.c                                       :+:      :+:    :+:   */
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
** c->size holds the cuts: turns them into the size of each chunk.
*/
static void	cuts_to_sizes(t_chunks *c)
{
	int	j;

	j = c->k;
	while (--j > 0)
		c->size[j] -= c->size[j - 1];
}

/*
** p: the pushed ranks, q: their order. The chunk of a number is the range
** of orders it falls in. Numbers never pushed stay at -1.
*/
void	chunk_ids(t_chunks *c, const int *p, const int *q, int m)
{
	int	i;
	int	j;

	i = -1;
	while (++i < m)
	{
		j = 0;
		while (j < c->k - 1 && q[i] >= c->size[j])
			j++;
		c->id[p[i]] = j;
	}
	cuts_to_sizes(c);
}

/*
** --chunks k: k equal ranges of ranks, as the student says.
*/
void	forced_chunks(t_chunks *c, int n, int k)
{
	int	r;

	if (k > n)
		k = n;
	c->k = k;
	c->forced = 1;
	memset(c->size, 0, sizeof(int) * (MAX_CHUNKS + 1));
	r = -1;
	while (++r < n)
	{
		c->id[r] = (long)r * k / n;
		c->size[c->id[r]]++;
	}
}

void	chunks_free(t_chunks *c)
{
	free(c->id);
	free(c->size);
	c->id = NULL;
	c->size = NULL;
	c->k = 0;
	c->window = 0;
}

/*
** Real chunks are pushed in the order they sit in A: inside a chunk, when
** a number is pushed says little about its value. A sliding window or a
** selection sort pushes in (almost) value order: those are no chunks.
** Spearman correlation inside each chunk, weighted by its size.
*/
int	chunks_look_real(const int *q, int m, const int *cut, int k)
{
	double	sum;
	double	d;
	int		start;
	int		j;
	int		i;

	if (k < 2 || m < k * MIN_MEAN_CHUNK)
		return (0);
	sum = 0;
	start = 0;
	j = -1;
	while (++j < k)
	{
		d = 0;
		i = start - 1;
		while (++i < cut[j])
			d += (double)(q[i] - i) *(q[i] - i);
		sum += (cut[j] - start) * (1 - 6 * d / ((double)(cut[j] - start)
					* (cut[j] - start) * (cut[j] - start) - (cut[j] - start)));
		start = cut[j];
	}
	return (sum / m < MAX_ORDER);
}
