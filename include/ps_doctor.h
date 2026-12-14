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
# define EVAL_FILE "ps_eval_fail.txt"
# define MODE_WINDOW 1
# define MODE_PIPE 2
# define MAX_OUTPUT 67108864
# define NUL_MARK 1
# define MAX_FLAGS 8
# define GRADE_LEN 12
# define MIN_CHUNK 3
# define MIN_PUSHED 60
# define MIN_MEAN_CHUNK 5
# define MAX_CHUNKS 100
# define MAX_ORDER 0.35
# define MIN_WINDOW 3
# define MIN_TURK 10
# define TB_TOP 1
# define TB_MOVE 2
# define TB_ORDER 3
# define TB_RANK 4
# define MIN_SPLITS 3
# define MIN_ZONES 6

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
	P_EXEC,
	P_TOO_BIG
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

enum e_expect
{
	E_ERROR,
	E_NOTHING,
	E_SORTED
};

typedef struct s_case
{
	const char	*name;
	const char	*args;
	int			count;
	int			expect;
}	t_case;

typedef struct s_opts
{
	char	*flags[MAX_FLAGS];
	int		count;
	int		bench;
	int		chunks;
	int		old_scale;
	char	strategy[64];
	char	disorder[24];
}	t_opts;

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
	int	len;
	int	saved;
	int	kind;
}	t_spot;

/*
** What the pushes to B (before the first pa, at index end) show.
** Chunks (k > 0): id is the chunk of each rank, size the size of each.
** Sliding window (window > 0): each pb took a number whose order among the
** pushed ones was at most (pushed so far) + window; id is that order.
** id is -1 for a number not pushed before the first pa. pushed: how many
** pb before the first pa (-1 without memory), out of n numbers.
*/
typedef struct s_chunks
{
	int	*id;
	int	*size;
	int	k;
	int	end;
	int	forced;
	int	window;
	int	window_max;
	int	pushed;
	int	n;
}	t_chunks;

/*
** B kept in order while pushing (Turk, or insertion into B). For the i-th
** push past the first two: at, the index of that pb; pick, the rank it
** pushed and cost, what that rank cost (rotations to bring it and its
** place in B on top, rr/rrr counted once); best and low: a cheapest rank
** then, and its cost. worse: pushes that were not the cheapest, extra:
** the moves they cost more. The same for the way back (pa into A kept in
** order): start, the first pa (not judged); chosen, the pa that took a
** number below the top of B; why it was not judged: TB_TOP when none did,
** TB_MOVE (a move other than pa or a rotation), TB_ORDER (A out of order
** after a pa), TB_RANK (B came back in rank order, from the biggest).
** spent: the moves played before each push. chose: pushes of another
** number than the top of A left by the last pb; none makes an insertion
** sort (insert), with longway pushes that took long_extra moves more than
** the shortest turn of B.
*/
typedef struct s_turk
{
	int	*at;
	int	*pick;
	int	*cost;
	int	*best;
	int	*low;
	int	*spent;
	int	count;
	int	worse;
	int	extra;
	int	mixed;
	int	start;
	int	chosen;
	int	why;
	int	chose;
	int	insert;
	int	longway;
	int	long_extra;
}	t_turk;

/*
** What find_turk works on: the stacks, where each rank sits in B (idx),
** and the cost of each rank in A now (now).
*/
typedef struct s_scan
{
	t_ps	ps;
	int		*idx;
	int		*now;
	int		best;
	int		low;
}	t_scan;

/*
** Selection: each pb pushed the smallest number of A. worse: the pushes
** that took the long way round A, extra: the moves that cost more.
*/
typedef struct s_sel
{
	int	count;
	int	worse;
	int	extra;
}	t_sel;

/*
** Bubble sort in A only (sa, ra, a few rra): pass k ends at op end[k], with
** swaps[k] sa in it (a pass is n ra). empty: full turns of A (n ra in a
** row) without a sa, a sure waste of empty_moves moves.
*/
typedef struct s_bubble
{
	int	*end;
	int	*swaps;
	int	passes;
	int	total;
	int	empty;
	int	empty_moves;
}	t_bubble;

/*
** Merge sort: a merge sends the smaller of 2 sorted runs to the bottom of
** a stack, again and again (ra, or pa + ra; rb, or pb + rb on B). Merge k:
** moves start[k] to end[k], on stack[k] (0 = A), same[k] numbers from that
** stack and other[k] from the other one. whole: the last merge holds all
** the numbers. clear[k]: 0 when the stack turned right before or after
** (those turns may belong to the merge: its run sizes are not sure).
** longway: blocks brought back on top with r (the long way) instead of
** rr. cur: the merge being read {stack or -1, start, last number sent,
** same, other}.
*/
typedef struct s_merge
{
	int	*start;
	int	*end;
	int	*same;
	int	*other;
	int	*stack;
	int	*clear;
	int	count;
	int	cap;
	int	whole;
	int	longway;
	int	long_extra;
	int	cur[5];
}	t_merge;

/*
** Quicksort: a split is a run of pb/ra (of A) or pa/rb (of B) that touches
** each number once, pushes at least 3 of them in mixed order, keeps some,
** and pushes only the smaller ones (A: rank < split) or the bigger ones
** (B: rank >= split). Ops [start, end). who: the rank each op moved.
** low_min: the smallest rank of the lower side (pushed for A, kept for
** B), up_max: the biggest of the other side. piv_lo, piv_hi: the splits
** the moves allow (the same one when the ranks have no gap).
*/
typedef struct s_part
{
	int	start;
	int	end;
	int	split;
	int	split2;
	int	moved;
	int	in_a;
	int	depth;
	int	low_min;
	int	up_max;
	int	piv_lo;
	int	piv_hi;
}	t_part;

typedef struct s_quick
{
	t_part	*p;
	int		*who;
	int		count;
	int		in_a;
	int		in_b;
	int		two;
	int		depth;
	int		msd;
	int		n;
}	t_quick;

/*
** 2 pivots: a split sends each number of a segment to one of 3 zones.
** Split of A: pb + rb (low, bottom of B), pb (mid), ra (high, stays).
** Split of B: rb (low, stays), pa + ra (mid, bottom of A), pa (high).
** open: the number just pushed, which may still go down to low (A) or
** mid (B). zone and seen per rank, cnt: the depth each rank reached.
*/
typedef struct s_q3run
{
	int	kind;
	int	start;
	int	open;
	int	last;
	int	dir;
}	t_q3run;

typedef struct s_q3
{
	t_q3run		r;
	t_quick		*q;
	t_ps		*ps;
	const t_ops	*ops;
	int			*seen;
	int			*zone;
	int			*cnt;
	int			x;
}	t_q3;

/*
** The run of moves being read by find_quick.
*/
typedef struct s_qrun
{
	int	kind;
	int	start;
	int	lo_push;
	int	hi_push;
	int	lo_kept;
	int	hi_kept;
	int	moved;
	int	kept;
	int	last;
	int	dir;
}	t_qrun;

typedef struct s_report
{
	t_ops		best;
	t_spot		*spots;
	int			nspots;
	int			spots_cap;
	int			saved;
	int			sorted;
	int			piped;
	int			exit_code;
	t_chunks	ch;
	t_turk		tk;
	t_turk		tb;
	t_sel		sel;
	t_quick		qk;
	t_bubble	bb;
	t_merge		mg;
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
	int		too_big;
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
	int		exit_code;
	char	grade[GRADE_LEN];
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

/* options */
t_opts		*options(void);
int			take_flags(int argc, char **argv);
const char	*flags_text(void);
int			put_flags(char **av, int copy);
void		find_strategy(const char *path, const int *values, int n,
				const t_exec *ex);
void		print_strategy(void);
int			probe_scale(const char *path, const int *values, int n,
				t_exec *b);

/* parse */
int			parse_numbers(int argc, char **argv, int **out);
int			parse_int(const char **s, int *out);
int			count_words(int argc, char **argv);
void		explain_numbers(int argc, char **argv);
int			parse_ops(const char *text, t_ops *ops);
char		*read_all(int fd);
long		mark_nul(char *s, long len);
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
const char	*scale_text(void);
int			new_limit(int n, int t);
const char	*new_name(int t);
int			new_tier(int n, int count);
const char	*top_grade(void);
int			next_target(int n, int count, const char **name);
int			find_chunks(const int *ranks, int n, const t_ops *ops,
				t_report *r);
int			chunk_cuts(const int *q, int m, int *cut);
int			merge_chunks(int *cut, int k);
int			chunks_look_real(const int *q, int m, const int *cut, int k);
void		chunk_ids(t_chunks *c, const int *p, const int *q, int m);
void		forced_chunks(t_chunks *c, int n, int k);
void		find_window(t_chunks *c, const int *p, const int *q, int m);
void		window_bounds(t_chunks *c, const int *ranks, int n,
				const t_ops *ops);
int			find_turk(const int *ranks, int n, const t_ops *ops, t_report *r);
void		insertion_verdict(t_turk *t);
void		price_a(t_scan *s, int n);
void		price_b(t_scan *s, int n);
int			back_other_move(const t_ops *ops, int i);
int			turk_cost(int i, int j, int na, int nb);
int			in_order(const t_stack *s, int up);
int			turk_alloc(t_turk *t, t_scan *s, int n);
int			find_turk_back(const int *ranks, int n, const t_ops *ops,
				t_report *r);
void		turk_free(t_turk *t);
void		print_insert(const t_turk *t);
void		print_bubble(const t_bubble *b);
int			find_bubble(const int *ranks, int n, const t_ops *ops,
				t_report *r);
void		bubble_free(t_bubble *b);
void		print_merge(const t_merge *m);
void		print_msd(const t_quick *q);
int			find_merge(const int *ranks, int n, const t_ops *ops,
				t_report *r);
void		merge_close(t_merge *m, const t_ps *ps, const t_ops *ops, int i);
void		merge_free(t_merge *m);
int			merge_alloc(t_merge *m, int cap);
void		print_turk(const t_report *r);
void		print_select(const t_report *r);
void		print_quick(const t_report *r);
int			find_quick(const int *ranks, int n, const t_ops *ops,
				t_report *r);
int			quick_scan(t_quick *q, t_ps *ps, const t_ops *ops, int *seen);
void		quick_free(t_quick *q);
void		part_bounds(t_part *p, const t_qrun *r);
void		find_msd(t_quick *q, int n);
void		quick3_scan(t_q3 *s);
void		quick3_close(t_q3 *s, int end);
int			find_select(const int *ranks, int n, const t_ops *ops,
				t_report *r);
void		chunks_free(t_chunks *c);
void		print_chunks(const t_report *r);
int			chunks_expected(void);
const char	*chunks_why(const t_chunks *c, char *buf, int size);
void		print_no_chunks(const t_chunks *c);
void		print_back_why(int why);
void		print_phases(const t_ops *ops, const t_report *r);
void		print_bench(int n, const t_report *r);

/* check */
int			check_pipe(int *values, int n, int window);
int			check_program(const char *path, int *values, int n, int window);
void		print_bad_line(const char *text, int line);

/* report */
int			out(const char *format, ...);
void		print_mix(const t_ops *ops);
void		count_ops(const t_ops *ops, int *counts);
void		print_advice(int n, const t_ops *ops, const t_report *r);
void		print_target(int n, int count);
int			looks_like_radix(int n, const t_ops *ops);
void		print_report(const int *ranks, int n, const t_ops *ops,
				const t_report *r);
void		print_unsorted(const t_ps *ps);
void		print_spots(const t_report *r);
void		print_sorted(int n, const t_ops *ops, const t_report *r);

/* batch */
int			batch_main(int argc, char **argv);
int			random_values(int *v, int n);
int			append(t_ops *buf, const char *data, long len);
int			next_order(int *v, int n);
int			count_orders(int n);
void		print_problem(const t_run *run);
void		print_hint(int problem);
void		print_exit_codes(const t_batch *b);
int			exec_problem(t_run *run, const t_exec *ex);
char		**build_argv(const char *path, const int *values, int n);
char		*find_in_path(const char *name);
int			is_folder(const char *path);
const char	*find_program(const char *arg);
void		collect_output(pid_t pid, int *fds, t_exec *ex);
char		*buf_text(t_ops *buf);
int			parse_count(const char *s, int *out);
int			timeout_s(void);
long		now_ms(void);
int			run_all(t_batch *b);
int			run_program(const char *path, const int *values, int n,
				t_exec *ex);
int			run_args(const char *path, char **av, t_exec *ex);
void		evaluate(t_run *run, t_exec *ex);
int			print_summary(const t_batch *b);
void		print_worst_runs(const t_batch *b);
t_run		**sorted_runs(const t_batch *b);
int			save_worst(const t_batch *b);

/* eval */
int			eval_main(int argc, char **argv);
int			eval_cases(const t_case **cases);
char		**case_argv(const char *path, const t_case *c);
void		free_argv(char **av);
void		print_see(const t_case *c, char **av, int leaks);
const char	*judge_case(const t_case *c, char **av, t_exec *ex);
const char	*ran_badly(const t_exec *ex);
char		**valgrind_argv(const char *valgrind, char **av);
const char	*judge_leaks(const t_exec *ex);

/* viz */
int			viz_open(const int *ranks, int n, const t_ops *ops,
				const t_report *r);

#endif
