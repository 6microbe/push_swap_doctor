/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   explain.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "ps_doctor.h"

static int	is_space(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

/*
** Parses the word at w into v[k]. Says why when it is not a new int.
*/
static int	check_word(const char *w, int *v, int k)
{
	const char	*s;
	int			len;
	int			i;

	s = w;
	len = 0;
	while (w[len] && !is_space(w[len]))
		len++;
	if (!parse_int(&s, &v[k]))
	{
		fprintf(stderr, "Error: \"%.*s\" is not an int (from -2147483648 "
			"to 2147483647)\n", len, w);
		return (0);
	}
	i = -1;
	while (++i < k)
	{
		if (v[i] == v[k])
		{
			fprintf(stderr, "Error: %d is there twice\n", v[k]);
			return (0);
		}
	}
	return (1);
}

/*
** Checks each word of arg. Returns 0 after the first wrong one.
*/
static int	scan_arg(const char *s, int *v, int *k)
{
	while (*s)
	{
		while (is_space(*s))
			s++;
		if (*s && !check_word(s, v, (*k)++))
			return (0);
		while (*s && !is_space(*s))
			s++;
	}
	return (1);
}

/*
** Called when parse_numbers refused the arguments: says which one is wrong.
*/
void	explain_numbers(int argc, char **argv)
{
	int	*v;
	int	k;
	int	i;

	v = NULL;
	if (count_words(argc, argv) > 0)
		v = malloc(sizeof(int) * count_words(argc, argv));
	k = 0;
	i = -1;
	while (v && ++i < argc)
		if (!scan_arg(argv[i], v, &k))
			i = argc + 1;
	if (k == 0)
		fprintf(stderr, "Error: no numbers given\n");
	else if (i == argc)
		fprintf(stderr, "Error: numbers must be distinct ints\n");
	free(v);
}
