/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "ps_doctor.h"

#define PINK "\033[35m"
#define RED "\033[31m"
#define RESET "\033[0m"

/*
** Shows a bad line with its invisible characters, like "sa\r" or "sa ".
*/
void	print_bad_line(const char *text, int line)
{
	const char	*s;
	int			len;
	int			i;

	if (line < 0)
	{
		fprintf(stderr, "Error: out of memory\n");
		return ;
	}
	s = line_at(text, line, &len);
	fprintf(stderr, "Error: line %d is not a push_swap operation: \"", line);
	i = -1;
	while (++i < len && i < 40)
	{
		if (s[i] == '\r' || s[i] == '\t' || s[i] == NUL_MARK)
			fprintf(stderr, "\\%c",
				"rt0"[(s[i] == '\t') + 2 * (s[i] == NUL_MARK)]);
		else
			fputc(s[i], stderr);
	}
	fprintf(stderr, "\"\n(one operation per line, nothing else)\n");
	if (!strncmp(s, "Error", 5))
		fprintf(stderr, "Error goes on stderr: write(2, \"Error\\n\", 6)\n");
}

static int	report_text(int *values, int n, const char *text, int mode)
{
	t_ops		ops;
	t_report	r;
	int			*ranks;
	int			code;
	int			bad;

	memset(&ops, 0, sizeof(ops));
	memset(&r, 0, sizeof(r));
	code = 1;
	bad = parse_ops(text, &ops);
	if (bad)
		print_bad_line(text, bad);
	ranks = to_ranks(values, n);
	if (bad == 0 && ranks && analyze(ranks, n, &ops, &r))
	{
		r.piped = mode & MODE_PIPE;
		print_report(ranks, n, &ops, &r);
		code = !r.sorted;
		if ((mode & MODE_WINDOW) && (r.sorted || ops.count))
			viz_open(ranks, n, &ops, &r);
	}
	free(ranks);
	ops_free(&ops);
	report_free(&r);
	return (code);
}

/*
** Reads the output of push_swap from a pipe.
*/
int	check_pipe(int *values, int n, int window)
{
	char	*text;
	int		code;

	if (isatty(0))
	{
		fprintf(stderr, "Give push_swap to ps_doctor: "
			"./ps_doctor ../push_swap/push_swap <numbers>\n"
			"or pipe its output: ./push_swap $ARG | ./ps_doctor $ARG\n");
		return (2);
	}
	text = read_all(0);
	if (!text)
		return (1);
	code = report_text(values, n, text, window | MODE_PIPE);
	free(text);
	return (code);
}

static int	print_failure(const t_run *run, int n)
{
	out("\n" PINK "push_swap doctor" RESET "\n\n");
	out("Numbers     %d\nResult      " RED "KO" RESET ": ", n);
	print_problem(run);
	out("\n");
	print_hint(run->problem);
	out("\n");
	return (1);
}

/*
** Runs push_swap itself: a crash, an endless loop or an Error is seen.
*/
int	check_program(const char *path, int *values, int n, int window)
{
	t_exec	ex;
	t_run	run;
	int		code;

	if (is_folder(path) || access(path, X_OK) != 0)
	{
		fprintf(stderr, "Error: cannot run %s: give the program itself, "
			"built with make, like ../push_swap/push_swap\n", path);
		return (2);
	}
	memset(&run, 0, sizeof(run));
	if (!run_program(path, values, n, &ex))
		ex.text = NULL;
	if (exec_problem(&run, &ex))
		code = print_failure(&run, n);
	else
		code = report_text(values, n, ex.text, window);
	free(ex.text);
	free(ex.err);
	return (code);
}
