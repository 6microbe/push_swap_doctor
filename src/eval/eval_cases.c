/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eval_cases.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include "ps_doctor.h"

/*
** What the evaluation tries. A case with a count and no args gets
** generated numbers: 1 to count (already sorted), or random ones.
*/
int	eval_cases(const t_case **list)
{
	static const t_case	cases[] = {
	{"duplicate", "1 2 1", 0, E_ERROR},
	{"duplicate, far apart", "8 3 5 1 9 3", 0, E_ERROR},
	{"not a number", "1 a 3", 0, E_ERROR},
	{"digits then a letter", "1 2a 3", 0, E_ERROR},
	{"over INT_MAX", "1 2147483648", 0, E_ERROR},
	{"under INT_MIN", "1 -2147483649", 0, E_ERROR},
	{"far over INT_MAX", "1 99999999999999999999", 0, E_ERROR},
	{"sign alone", "1 - 3", 0, E_ERROR},
	{"two signs", "1 --2 3", 0, E_ERROR},
	{"no arguments", NULL, 0, E_NOTHING},
	{"one number", "42", 0, E_NOTHING},
	{"already sorted", "1 2 3 4 5", 0, E_NOTHING},
	{"already sorted, 100 numbers", NULL, 100, E_NOTHING},
	{"INT_MIN and INT_MAX", "2147483647 -2147483648 0", 0, E_SORTED},
	{"random, 5 numbers", NULL, 5, E_SORTED},
	{"random, 100 numbers", NULL, 100, E_SORTED},
	{"random, 500 numbers", NULL, 500, E_SORTED}};

	*list = cases;
	return (sizeof(cases) / sizeof(cases[0]));
}

static char	**words_argv(char **av, const char *args)
{
	int	k;
	int	len;

	k = 1;
	while (args && *args)
	{
		while (*args == ' ')
			args++;
		len = 0;
		while (args[len] && args[len] != ' ')
			len++;
		if (len > 0)
			av[k] = strndup(args, len);
		if (len > 0 && !av[k++])
			return (NULL);
		args += len;
	}
	return (av);
}

static char	**numbers_argv(char **av, const t_case *c)
{
	int	*v;
	int	i;

	v = malloc(sizeof(int) * c->count);
	if (!v || (c->expect == E_SORTED && !random_values(v, c->count)))
	{
		free(v);
		return (NULL);
	}
	i = -1;
	while (c->expect != E_SORTED && ++i < c->count)
		v[i] = i + 1;
	i = -1;
	while (++i < c->count)
	{
		av[i + 1] = malloc(12);
		if (!av[i + 1])
			break ;
		snprintf(av[i + 1], 12, "%d", v[i]);
	}
	free(v);
	if (i < c->count)
		return (NULL);
	return (av);
}

/*
** av for one case: av[0] is path (not copied), then the push_swap options
** and the numbers, each in its own string.
*/
char	**case_argv(const char *path, const t_case *c)
{
	char	**av;
	int		size;
	int		f;

	size = c->count;
	if (c->args)
		size = count_words(1, (char **)&c->args);
	av = calloc(size + MAX_FLAGS + 2, sizeof(char *));
	if (!av)
		return (NULL);
	av[0] = (char *)path;
	f = put_flags(av, 1);
	if (f < 0 || (c->args && !words_argv(av + f, c->args))
		|| (!c->args && c->count && !numbers_argv(av + f, c)))
	{
		free_argv(av);
		return (NULL);
	}
	return (av);
}

void	free_argv(char **av)
{
	int	i;

	i = 1;
	while (av && av[i])
		free(av[i++]);
	free(av);
}
