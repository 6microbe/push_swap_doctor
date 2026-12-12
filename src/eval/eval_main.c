/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eval_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include "ps_doctor.h"

#define GREEN "\033[32m"
#define RED "\033[31m"
#define PINK "\033[35m"
#define DIM "\033[2m"
#define RESET "\033[0m"

static void	print_line(const t_case *c, char **av, const char *reason,
	int leaks)
{
	if (reason)
		out("  " RED "KO" RESET "  %s", c->name);
	else
		out("  " GREEN "OK" RESET "  %s", c->name);
	if (c->args)
		out(DIM ": %s" RESET "\n", c->args);
	else if (!c->count)
		out(DIM ": (nothing)" RESET "\n");
	else
		out("\n");
	if (reason)
		out("      -> %s\n", reason);
	if (reason && leaks && c->args)
		out("      see: valgrind --leak-check=full --show-leak-kinds=all "
			"%s %s\n", av[0], c->args);
	else if (reason && leaks)
		out("      see: valgrind --leak-check=full --show-leak-kinds=all "
			"%s <numbers>\n", av[0]);
}

/*
** Runs one case, under valgrind when valgrind is not NULL.
*/
static int	run_one(const char *path, const t_case *c, const char *valgrind)
{
	t_exec		ex;
	char		**av;
	char		**all;
	const char	*reason;

	av = case_argv(path, c);
	all = NULL;
	if (av && valgrind)
		all = valgrind_argv(valgrind, av);
	if (!av || (valgrind && !all))
		return (0);
	if (valgrind && run_args(valgrind, all, &ex))
		reason = judge_leaks(&ex);
	else if (valgrind)
		reason = "could not start valgrind";
	else if (run_args(path, av, &ex))
		reason = judge_case(c, av, &ex);
	else
		reason = "could not be started";
	print_line(c, av, reason, valgrind != NULL);
	free(ex.text);
	free(ex.err);
	free(all);
	free_argv(av);
	return (reason == NULL);
}

static int	run_cases(const char *path, const char *valgrind)
{
	const t_case	*cases;
	int				count;
	int				failed;
	int				i;

	count = eval_cases(&cases);
	failed = 0;
	i = -1;
	while (++i < count)
		failed += !run_one(path, &cases[i], valgrind);
	return (failed);
}

static int	print_end(int failed)
{
	if (failed)
		out("\n" RED "%d problem(s)" RESET ": each one can fail the "
			"evaluation.\n\n", failed);
	else
		out("\n" GREEN "All good." RESET "\n\n");
	return (failed > 0);
}

/*
** --eval: what the evaluation checks besides the sort itself.
** No DEBUGINFOD_URLS: valgrind (Fedora) would wait for the network.
*/
int	eval_main(int argc, char **argv)
{
	char	*valgrind;
	int		failed;

	if (argc != 1 || is_folder(argv[0]) || access(argv[0], X_OK) != 0)
	{
		fprintf(stderr, "Usage: ./ps_doctor --eval ../push_swap/push_swap\n"
			"(push_swap itself, built with make)\n");
		return (2);
	}
	out("\n" PINK "push_swap doctor: evaluation checks" RESET "\n\n"
		"Errors and special inputs\n");
	failed = run_cases(argv[0], NULL);
	out("\nLeaks and memory errors (valgrind)\n");
	valgrind = find_in_path("valgrind");
	unsetenv("DEBUGINFOD_URLS");
	if (valgrind)
		failed += run_cases(argv[0], valgrind);
	else
		out("  " DIM "valgrind not found: leaks not checked (Fedora: "
			"sudo dnf install valgrind,\n  Ubuntu: sudo apt install "
			"valgrind)" RESET "\n");
	free(valgrind);
	return (print_end(failed));
}
