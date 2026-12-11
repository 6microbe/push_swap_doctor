/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   numbers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include <unistd.h>
#include "ps_doctor.h"

static int	count_words(int argc, char **argv)
{
	int	count;
	int	i;
	int	j;

	count = 0;
	i = -1;
	while (++i < argc)
	{
		j = 0;
		while (argv[i][j])
		{
			while (argv[i][j] == ' ' || (argv[i][j] >= 9 && argv[i][j] <= 13))
				j++;
			if (argv[i][j])
				count++;
			while (argv[i][j] && argv[i][j] != ' '
				&& !(argv[i][j] >= 9 && argv[i][j] <= 13))
				j++;
		}
	}
	return (count);
}

/*
** Reads an int at *s and moves *s after it. Returns 0 on bad input.
*/
static int	parse_int(const char **s, int *out)
{
	long	value;
	int		sign;
	int		digits;

	sign = 1;
	if (**s == '+' || **s == '-')
		if (*(*s)++ == '-')
			sign = -1;
	value = 0;
	digits = 0;
	while (**s >= '0' && **s <= '9')
	{
		value = value * 10 + (*(*s)++ - '0');
		if (value * sign > INT_MAX || value * sign < INT_MIN)
			return (0);
		digits++;
	}
	if (!digits || (**s && **s != ' ' && !(**s >= 9 && **s <= 13)))
		return (0);
	*out = (int)(value * sign);
	return (1);
}

static int	has_duplicate(const int *v, int n)
{
	int	i;
	int	j;

	i = -1;
	while (++i < n)
	{
		j = i;
		while (++j < n)
			if (v[i] == v[j])
				return (1);
	}
	return (0);
}

static int	fill(int argc, char **argv, int *v)
{
	const char	*s;
	int			i;
	int			k;

	k = 0;
	i = -1;
	while (++i < argc)
	{
		s = argv[i];
		while (*s)
		{
			while (*s == ' ' || (*s >= 9 && *s <= 13))
				s++;
			if (*s && !parse_int(&s, &v[k++]))
				return (0);
		}
	}
	return (1);
}

/*
** Same rules as push_swap: ints only, no duplicates. Returns the count,
** or -1 (and nothing allocated) when the input is invalid.
*/
int	parse_numbers(int argc, char **argv, int **out)
{
	int	n;

	n = count_words(argc, argv);
	*out = NULL;
	if (n == 0)
		return (-1);
	*out = malloc(sizeof(int) * n);
	if (!*out)
		return (-1);
	if (!fill(argc, argv, *out) || has_duplicate(*out, n))
	{
		free(*out);
		*out = NULL;
		return (-1);
	}
	return (n);
}
