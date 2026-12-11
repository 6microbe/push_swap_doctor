/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_doctor.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_DOCTOR_H
# define PS_DOCTOR_H

# include <stdlib.h>
# include <sys/types.h>

# define OP_COUNT 11
# define MAX_PASSES 10
# define SHOWN_SPOTS 8
# define SPOT_MOVES 1
# define SPOT_PAIR 2
# define SPOT_EMPTY 3
# define TIMEOUT_S 10
# define SHOWN_RUNS 10
# define WORST_FILE "ps_worst.txt"

enum e_status
{
	RUN_OK,
	RUN_KO,
	RUN_ERROR
};

enum e_problem
{
	P_NONE,
	P_IN_B,
	P_ORDER,
	P_ERROR,
	P_BAD_OP,
	P_CRASH,
	P_TIMEOUT,
	P_EXIT,
	P_EXEC
};

enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR
};

typedef struct s_stack
{
	int	*v;
	int	size;
}	t_stack;

typedef struct s_ps
{
	t_stack	a;
	t_stack	b;
	int		n;
}	t_ps;

typedef struct s_ops
{
	char	*op;
	int		count;
	int		cap;
}	t_ops;

typedef struct s_spot
{
	int	index;
	int	saved;
	int	kind;
}	t_spot;

typedef struct s_report
{
	t_ops	best;
	t_spot	*spots;
	int		nspots;
	int		spots_cap;
	int		saved;
	int		sorted;
}	t_report;

typedef struct s_seg
{
	char	*a;
	char	*b;
	char	*orig;
	int		na;
	int		nb;
	int		count;
	int		start;
}	t_seg;

typedef struct s_exec
{
	char	*text;
	char	*err;
	int		exit_code;
	int		signal;
	int		timed_out;
}	t_exec;

typedef struct s_run
{
	int		*values;
	int		n;
	int		count;
	int		status;
	int		problem;
	int		detail;
	int		wasted;
	char	grade[4];
}	t_run;

typedef struct s_batch
{
	const char	*path;
	t_run		*runs;
	int			size;
	int			total;
	int			all_orders;
}	t_batch;

typedef struct s_pass
{
	t_ps		ps;
	t_ops		out;
	t_seg		seg;
	int			*origin;
	t_report	*r;
}	t_pass;

/* parse */
int			parse_numbers(int argc, char **argv, int **out);
int			parse_ops(const char *text, t_ops *ops);
char		*read_all(int fd);
int			op_from_word(const char *word, int len);
const char	*line_at(const char *text, int line, int *len);
const char	*op_name(int op);

/* core */
int			swap_top(t_stack *s);
int			push_top(t_stack *from, t_stack *to);
int			rotate(t_stack *s, int reverse);
int			ps_init(t_ps *ps, const int *values, int n);
void		ps_free(t_ps *ps);
int			apply_op(t_ps *ps, int op);
int			apply_single(t_ps *ps, int op);
int			*to_ranks(const int *values, int n);
int			cmp_int(const void *x, const void *y);
int			is_sorted(const t_ps *ps);
int			ops_push(t_ops *ops, int op);
void		ops_free(t_ops *ops);
int			ops_copy(t_ops *dst, const t_ops *src);
int			replay(t_ps *ps, const t_ops *ops, int upto);

/* analyze */
int			analyze(const int *ranks, int n, const t_ops *ops, t_report *r);
int			optimize_pass(const int *ranks, int n, t_ops *ops, t_report *r);
int			reduce_stack(char *moves, int count, int size);
int			merge_stacks(t_seg *seg, t_ops *out);
int			remove_push_pairs(t_pass *p);
void		seg_add(t_pass *p, int op, int i);
int			pass_init(t_pass *p, const int *ranks, int n, int count);
void		pass_free(t_pass *p);
int			add_spot(t_report *r, int index, int saved, int kind);
void		report_free(t_report *r);
int			grade(int n, int count, char *out);

/* report */
void		print_report(const int *ranks, int n, const t_ops *ops,
				const t_report *r);
void		print_unsorted(const t_ps *ps);
void		print_spots(const t_report *r);

/* batch */
int			batch_main(int argc, char **argv);
int			random_values(int *v, int n);
int			append(t_ops *buf, const char *data, long len);
int			next_order(int *v, int n);
int			count_orders(int n);
void		print_problem(const t_run *run);
void		collect_output(pid_t pid, int *fds, t_exec *ex);
char		*buf_text(t_ops *buf);
int			parse_count(const char *s, int *out);
int			timeout_s(void);
int			run_all(t_batch *b);
int			run_program(const char *path, const int *values, int n,
				t_exec *ex);
void		evaluate(t_run *run, t_exec *ex);
int			print_summary(const t_batch *b);
void		print_worst_runs(const t_batch *b);
int			save_worst(const t_batch *b);

/* viz */
int			viz_open(const int *ranks, int n, const t_ops *ops,
				const t_report *r);

#endif
