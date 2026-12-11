/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inputs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <unistd.h>
#include "ps_doctor.h"

static int	seen(const int *v, int count, int x)
{
	int	i;

	i = 0;
	while (i < count)
		if (v[i++] == x)
			return (1);
	return (0);
}

/*
** n distinct random ints in [-range, range], read from /dev/urandom.
*/
int	random_values(int *v, int n)
{
	unsigned int	raw;
	int				fd;
	int				range;
	int				count;

	fd = open("/dev/urandom", O_RDONLY);
	if (fd < 0)
		return (0);
	range = n * 10 + 100;
	count = 0;
	while (count < n)
	{
		if (read(fd, &raw, sizeof(raw)) != sizeof(raw))
			break ;
		raw = raw % (2 * range + 1);
		if (!seen(v, count, (int)raw - range))
			v[count++] = (int)raw - range;
	}
	close(fd);
	return (count == n);
}

static void	reverse(int *v, int from, int to)
{
	int	tmp;

	while (from < to)
	{
		tmp = v[from];
		v[from++] = v[to];
		v[to--] = tmp;
	}
}

/*
** Next order in lexicographic order (v must start sorted to get them all).
** Returns 0 after the last one.
*/
int	next_order(int *v, int n)
{
	int	i;
	int	j;
	int	tmp;

	i = n - 2;
	while (i >= 0 && v[i] >= v[i + 1])
		i--;
	if (i < 0)
		return (0);
	j = n - 1;
	while (v[j] <= v[i])
		j--;
	tmp = v[i];
	v[i] = v[j];
	v[j] = tmp;
	reverse(v, i + 1, n - 1);
	return (1);
}

int	count_orders(int n)
{
	int	f;

	f = 1;
	while (n > 1)
		f *= n--;
	return (f);
}
