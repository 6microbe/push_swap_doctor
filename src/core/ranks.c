/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ranks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

int	cmp_int(const void *x, const void *y)
{
	int	a;
	int	b;

	a = *(const int *)x;
	b = *(const int *)y;
	return ((a > b) - (a < b));
}

static int	find(const int *sorted, int n, int value)
{
	int	lo;
	int	hi;
	int	mid;

	lo = 0;
	hi = n - 1;
	while (lo < hi)
	{
		mid = (lo + hi) / 2;
		if (sorted[mid] < value)
			lo = mid + 1;
		else
			hi = mid;
	}
	return (lo);
}

/*
** Replaces each value by its rank (0 = smallest): bars scale nicely.
*/
int	*to_ranks(const int *values, int n)
{
	int	*sorted;
	int	*ranks;
	int	i;

	sorted = malloc(sizeof(int) * (n + 1));
	ranks = malloc(sizeof(int) * (n + 1));
	if (!sorted || !ranks)
	{
		free(sorted);
		free(ranks);
		return (NULL);
	}
	i = -1;
	while (++i < n)
		sorted[i] = values[i];
	qsort(sorted, n, sizeof(int), cmp_int);
	i = -1;
	while (++i < n)
		ranks[i] = find(sorted, n, values[i]);
	free(sorted);
	return (ranks);
}
