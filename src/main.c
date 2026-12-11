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

static int	usage(void)
{
	fprintf(stderr, "Usage:\n"
		"  ./push_swap $ARG | ./ps_doctor [-n] $ARG\n"
		"      report, then a window (-n: report only)\n"
		"  ./ps_doctor --batch ./push_swap <size> [runs]\n"
		"      run push_swap many times, like the evaluation\n");
	return (2);
}

/*
** Shows a bad line with its invisible characters, like "sa\r" or "sa ".
*/
static void	print_bad_line(const char *text, int line)
{
	const char	*s;
	int			len;
	int			i;

	s = line_at(text, line, &len);
	fprintf(stderr, "Error: line %d is not a push_swap operation: \"", line);
	i = -1;
	while (++i < len && i < 40)
	{
		if (s[i] == '\r')
			fprintf(stderr, "\\r");
		else if (s[i] == '\t')
			fprintf(stderr, "\\t");
		else
			fputc(s[i], stderr);
	}
	fprintf(stderr, "\"\n(one operation per line, nothing else)\n");
}

static int	load_ops(t_ops *ops)
{
	char	*text;
	int		bad;

	if (isatty(0))
	{
		fprintf(stderr, "Pipe your push_swap output: "
			"./push_swap $ARG | ./ps_doctor $ARG\n");
		return (0);
	}
	text = read_all(0);
	if (!text)
		return (0);
	bad = parse_ops(text, ops);
	if (bad > 0)
		print_bad_line(text, bad);
	else if (bad < 0)
		fprintf(stderr, "Error: out of memory\n");
	free(text);
	return (bad == 0);
}

static int	check(int *values, int n, int window)
{
	t_ops		ops;
	t_report	r;
	int			*ranks;
	int			code;

	memset(&ops, 0, sizeof(ops));
	memset(&r, 0, sizeof(r));
	code = 1;
	ranks = to_ranks(values, n);
	if (ranks && load_ops(&ops) && analyze(ranks, n, &ops, &r))
	{
		print_report(ranks, n, &ops, &r);
		code = !r.sorted;
		if (window && (r.sorted || ops.count))
			viz_open(ranks, n, &ops, &r);
	}
	free(ranks);
	ops_free(&ops);
	report_free(&r);
	return (code);
}

int	main(int argc, char **argv)
{
	int	*values;
	int	n;
	int	window;
	int	code;

	if (argc >= 2 && !strcmp(argv[1], "--batch"))
		return (batch_main(argc - 2, argv + 2));
	window = !(argc >= 2 && !strcmp(argv[1], "-n"));
	if (argc < 2 + !window)
		return (usage());
	n = parse_numbers(argc - 1 - !window, argv + 1 + !window, &values);
	if (n < 0)
	{
		fprintf(stderr, "Error: numbers must be distinct ints\n");
		return (2);
	}
	code = check(values, n, window);
	free(values);
	return (code);
}
