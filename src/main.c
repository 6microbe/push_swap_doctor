/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "ps_doctor.h"

static int	usage(int code)
{
	fprintf(stderr, "Usage:\n"
		"  ./ps_doctor [-n] ../push_swap/push_swap <numbers>\n"
		"      runs push_swap, then a report and a window (-n: no window)\n"
		"  ../push_swap/push_swap $ARG | ./ps_doctor [-n] $ARG\n"
		"      the same, from the output of push_swap\n"
		"  ./ps_doctor --batch ../push_swap/push_swap <size> [runs]\n"
		"      many random runs, like the evaluation\n"
		"  ./ps_doctor --eval ../push_swap/push_swap\n"
		"      error handling and leaks, like the evaluation\n"
		"Give your project folder instead of push_swap if you like.\n"
		"--simple --medium --complex --adaptive --bench go to push_swap.\n"
		"Grades follow the new subject (excellent, good, pass). A push_swap\n"
		"that refuses --bench gets the old 5/5 scale, or ask: --old-scale.\n");
	return (code);
}

/*
** Removes every "-n" from argv, wherever it is. Returns the new argc.
*/
static int	drop_no_window(int argc, char **argv, int *window)
{
	int	in;
	int	out;

	*window = 1;
	in = 1;
	out = 1;
	while (in < argc)
	{
		if (!strcmp(argv[in], "-n"))
			*window = 0;
		else
			argv[out++] = argv[in];
		in++;
	}
	argv[out] = NULL;
	return (out);
}

/*
** The first argument is push_swap itself when it is a path, not a number.
*/
static int	is_program(const char *arg)
{
	const char	*s;
	int			value;

	s = arg;
	if (strchr(arg, '/'))
		return (1);
	if (parse_int(&s, &value))
		return (0);
	return (access(arg, F_OK) == 0);
}

static int	bad_numbers(int argc, char **argv)
{
	explain_numbers(argc, argv);
	return (2);
}

int	main(int argc, char **argv)
{
	int	*values;
	int	n;
	int	window;
	int	program;
	int	code;

	argc = take_flags(argc, argv);
	if (argc >= 2 && !strcmp(argv[1], "--batch"))
		return (batch_main(argc - 2, argv + 2));
	if (argc >= 2 && !strcmp(argv[1], "--eval"))
		return (eval_main(argc - 2, argv + 2));
	argc = drop_no_window(argc, argv, &window);
	if (argc < 2 || !strcmp(argv[1], "-h") || !strcmp(argv[1], "--help"))
		return (usage(2 * (argc < 2)));
	program = is_program(argv[1]);
	n = parse_numbers(argc - 1 - program, argv + 1 + program, &values);
	if (n < 0)
		return (bad_numbers(argc - 1 - program, argv + 1 + program));
	if (program)
		code = check_program(argv[1], values, n, window);
	else
		code = check_pipe(values, n, window);
	free(values);
	return (code);
}
