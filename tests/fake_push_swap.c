/* A small push_swap for the tests (selection sort).
** PS_BUG makes it misbehave, to check that ps_doctor catches it:
**   error, crash, hang, ko, close  when the first number is the biggest
**   crash100  crashes on 100 numbers or more
**   overflow  compares with a - b, wrong on big numbers
**   space     prints "ra " with a trailing space
**   stderr    prints debug text on stderr (still a correct program)
**   stdin     tries to read stdin first (still a correct program)
**   exit1     sorts, then ends with exit code 1 (ko+exit1: wrong output, then 1)
** PS_CHUNKS sorts by chunks instead (see chunk_sort): N, N:half, irr, window.
** PS_ALGO=sel: selection sort, the shortest way. PS_ALGO=quick: quicksort; quick2: with 2 pivots.
** PS_ALGO=radix: binary radix sort (radix:b also sorts B on the next bit). PS_ALGO=turk: cost-based (Turk) sort; turk:both pushes all but 3
** and brings B back by cost (turk:bad forgets rr/rrr); turk:top pushes the top of A each
** time instead of the cheapest (an insertion sort, with rrr); turk:add prices
** ra/rb apart, no rr/rrr (not always the cheapest). PS_ALGO=insert: insertion
** sort (insert:bad turns B with rb only). PS_ALGO=bubble: bubble sort in A
** (bubble:bad: no early stop). PS_ALGO=bucket: bucket sort (bucket:bad: ra
** only, 2 buckets). PS_ALGO=merge: merge sort on 2 stacks (merge:bad: the
** long way back). PS_ALGO=msd: radix MSD, a quicksort split on the bits of
** the ranks (msd:bad also turns a whole stack back for nothing).
**   flags     knows --simple, --medium, --complex, --adaptive and --bench
**             (new subject). Without it, an option is an Error. */
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const char *bug;

static int is_bug(const char *name)
{
	return (bug && !strcmp(bug, name));
}

static int less(int x, int y)
{
	if (is_bug("overflow"))
		return (x - y < 0);
	return (x < y);
}

static void misbehave(void)
{
	if (is_bug("error")) { fprintf(stderr, "Error\n"); exit(1); }
	if (is_bug("crash")) { volatile int *p = NULL; *p = 1; }
	if (is_bug("hang")) { puts("ra"); fflush(stdout); for (;;) pause(); }
	if (is_bug("spam")) for (;;) puts("ra");
	if (is_bug("close")) { puts("ra"); fflush(stdout); close(1); for (;;) pause(); }
}

/* Same rules as push_swap: ints only, no duplicates. */
static int valid(int argc, char **argv)
{
	for (int i = 1; i < argc; i++)
	{
		char *end;
		errno = 0;
		long v = strtol(argv[i], &end, 10);
		if (!argv[i][0] || *end || errno || v < INT_MIN || v > INT_MAX
			|| !(isdigit((unsigned char)argv[i][0]) || isdigit((unsigned char)argv[i][1])))
			return (0);
		for (int j = 1; j < i; j++)
			if (atol(argv[j]) == v)
				return (0);
	}
	return (1);
}

static int sorted(int n, char **argv)
{
	for (int i = 1; i < n; i++)
		if (atol(argv[i]) > atol(argv[i + 1]))
			return (0);
	return (1);
}

/* Error handling, with the bugs --eval must catch. */
static int bad_input(int argc, char **argv)
{
	static void *volatile lost;
	if (is_bug("leak"))
		lost = malloc(64);
	lost = NULL;
	if (is_bug("noerr") || valid(argc, argv))
		return (0);
	if (is_bug("errout"))
		printf("Error\n");
	else if (is_bug("nonl"))
		fprintf(stderr, "Error");
	else
		fprintf(stderr, "Error\n");
	return (1);
}

/* --bench writes its lines on stderr, like the new subject,
** once the numbers are known to be valid. */
static const char *strategy = "Adaptive / O(n^2)";
static int bench;

static int take_flags(int argc, char **argv)
{
	while (argc > 1 && !strncmp(argv[1], "--", 2) && argv[1][2] != '\0'
		&& !isdigit((unsigned char)argv[1][2]))
	{
		if (!strcmp(argv[1], "--bench"))
			bench = 1;
		else
			strategy = argv[1] + 2;
		memmove(argv + 1, argv + 2, sizeof(char *) * (argc - 1));
		argc--;
	}
	return (argc);
}

/* Stacks are arrays, top first. */
static void rot(int *s, int n, int rev)
{
	int t;

	if (n < 2)
		return ;
	if (rev)
	{
		t = s[n - 1];
		memmove(s + 1, s, sizeof(int) * (n - 1));
		s[0] = t;
		return ;
	}
	t = s[0];
	memmove(s, s + 1, sizeof(int) * (n - 1));
	s[n - 1] = t;
}

static void push(int *from, int *nf, int *to, int *nt, const char *op)
{
	memmove(to + 1, to, sizeof(int) * *nt);
	to[0] = from[0];
	(*nt)++;
	(*nf)--;
	memmove(from, from + 1, sizeof(int) * *nf);
	puts(op);
}

/* Brings B back: the biggest number each time, by the shortest way. */
static void pull_back(int *a, int *na, int *b, int *nb)
{
	while (*nb)
	{
		int max = 0;
		for (int i = 1; i < *nb; i++)
			if (b[i] > b[max]) max = i;
		for (int k = 0; max <= *nb / 2 && k < max; k++) { rot(b, *nb, 0); puts("rb"); }
		for (int k = 0; max > *nb / 2 && k < *nb - max; k++) { rot(b, *nb, 1); puts("rrb"); }
		push(b, nb, a, na, "pa");
	}
}

/* Sliding window, no real chunks: pushes any rank below pushed + w.
** skip: turns away the first number inside the window (above i) that
** comes on top, once (not a strict window rule any more). */
static void window_sort(int *a, int n, int skip)
{
	int b[1000], na = n, nb = 0, i = 0, w = 1;

	while ((w + 1) * (w + 1) <= n) w++;
	w = w * 3 / 2;
	while (na)
	{
		if (skip && a[0] > i && a[0] <= i + w) { skip = 0; rot(a, na, 0); puts("ra"); }
		else if (a[0] <= i + w)
		{
			push(a, &na, b, &nb, "pb");
			if (b[0] <= i && nb > 1) { rot(b, nb, 0); puts("rb"); }
			i++;
		}
		else { rot(a, na, 0); puts("ra"); }
	}
	pull_back(a, &na, b, &nb);
}

/* Index in B (kept in decreasing order, rotated) above which x goes. */
static int b_target(int *b, int nb, int x)
{
	int best = -1, mx = 0;

	for (int j = 0; j < nb; j++)
	{
		if (b[j] > b[mx]) mx = j;
		if (b[j] < x && (best < 0 || b[j] > b[best])) best = j;
	}
	return (best < 0 ? mx : best);
}

/* Moves to bring A[i] and B[j] on top together: 4 ways, the cheapest. */
static int turk_cost(int i, int j, int na, int nb, int *way)
{
	int c[4] = {i > j ? i : j, (na - i) > (nb - j) ? na - i : nb - j,
		i + nb - j, na - i + j};

	*way = 0;
	for (int k = 1; k < 4; k++)
		if (c[k] < c[*way]) *way = k;
	return (c[*way]);
}

static void spin(int *s, int n, int count, int rev, const char *op)
{
	while (count-- > 0) { rot(s, n, rev); puts(op); }
}

static void turk_push(int *a, int *na, int *b, int *nb, int i)
{
	int j = b_target(b, *nb, a[i]), way, ri = i, rj = j;

	turk_cost(i, j, *na, *nb, &way);
	if (way == 0)
		for (; ri > 0 && rj > 0; ri--, rj--) { rot(a, *na, 0); rot(b, *nb, 0); puts("rr"); }
	if (way == 1)
	{
		ri = *na - i; rj = *nb - j;
		for (; ri > 0 && rj > 0; ri--, rj--) { rot(a, *na, 1); rot(b, *nb, 1); puts("rrr"); }
		spin(a, *na, ri, 1, "rra"); spin(b, *nb, rj, 1, "rrb");
	}
	if (way == 0) { spin(a, *na, ri, 0, "ra"); spin(b, *nb, rj, 0, "rb"); }
	if (way == 2) { spin(a, *na, i, 0, "ra"); spin(b, *nb, *nb - j, 1, "rrb"); }
	if (way == 3) { spin(a, *na, *na - i, 1, "rra"); spin(b, *nb, j, 0, "rb"); }
	push(a, na, b, nb, "pb");
}

static void sort_three(int *a, int na)
{
	while (!(na < 3 || (a[0] < a[1] && a[1] < a[2])))
	{
		if (a[0] > a[1] && a[0] > a[2]) { rot(a, na, 0); puts("ra"); }
		else if (a[1] > a[0] && a[1] > a[2]) { rot(a, na, 1); puts("rra"); }
		else { int t = a[0]; a[0] = a[1]; a[1] = t; puts("sa"); }
	}
	if (na == 2 && a[0] > a[1]) { int t = a[0]; a[0] = a[1]; a[1] = t; puts("sa"); }
}

/* Index in A (kept in increasing order, rotated) under which x goes:
** the smallest bigger number, else the smallest. */
static int a_target(int *a, int na, int x)
{
	int best = -1, mn = 0;

	for (int j = 0; j < na; j++)
	{
		if (a[j] < a[mn]) mn = j;
		if (a[j] > x && (best < 0 || a[j] < a[best])) best = j;
	}
	return (best < 0 ? mn : best);
}

/* turk:both: each pa takes the cheapest number of B (rotations of B and A,
** rr/rrr counted once). turk:bad prices ra + rb apart (no rr/rrr). */
static void turk_back(int *a, int *na, int *b, int *nb, int bad)
{
	while (*nb)
	{
		int best = 0, bc = 1 << 30, way, bw = 0;
		for (int i = 0; i < *nb; i++)
		{
			int j = a_target(a, *na, b[i]);
			int c = turk_cost(i, j, *nb, *na, &way);
			if (bad && way == 0) c = i + j;
			if (bad && way == 1) c = *nb - i + *na - j;
			if (c < bc) { bc = c; best = i; bw = way; }
		}
		int i = best, j = a_target(a, *na, b[best]);
		(void)bw;
		turk_cost(i, j, *nb, *na, &way);
		if (way == 0) for (; i > 0 && j > 0; i--, j--) { rot(a, *na, 0); rot(b, *nb, 0); puts("rr"); }
		if (way == 1) { i = *nb - i; j = *na - j;
			for (; i > 0 && j > 0; i--, j--) { rot(a, *na, 1); rot(b, *nb, 1); puts("rrr"); }
			spin(b, *nb, i, 1, "rrb"); spin(a, *na, j, 1, "rra"); }
		if (way == 0) { spin(b, *nb, i, 0, "rb"); spin(a, *na, j, 0, "ra"); }
		if (way == 2) { spin(b, *nb, i, 0, "rb"); spin(a, *na, *na - j, 1, "rra"); }
		if (way == 3) { spin(b, *nb, *nb - i, 1, "rrb"); spin(a, *na, j, 0, "ra"); }
		push(b, nb, a, na, "pa");
	}
}

/* turk:both / turk:bad: all but 3 to B (rb under the median), sort the
** 3, then B back by cost; min on top. */
static int turk_back_sort(int n, int *a, int bad)
{
	int b[1000], na = n, nb = 0, mid = 0, mn = 0;

	for (int i = 0; i < n; i++)
	{
		int below = 0;
		for (int j = 0; j < n; j++) below += a[j] < a[i];
		if (below == n / 2) mid = a[i];
	}
	while (na > 3)
	{
		push(a, &na, b, &nb, "pb");
		if (b[0] < mid && nb > 1) { rot(b, nb, 0); puts("rb"); }
	}
	sort_three(a, na);
	turk_back(a, &na, b, &nb, bad);
	for (int i = 0; i < na; i++) if (a[i] < a[mn]) mn = i;
	if (mn <= na / 2) spin(a, na, mn, 0, "ra"); else spin(a, na, na - mn, 1, "rra");
	return (1);
}

/* PS_ALGO=quick: quicksort. A segment (top s of A) is split around its
** median: smaller to B (pb), the rest ra; then rra to put them back (unless
** the segment is all of A). B segments: bigger to A (pa), the rest rb. */
static int qa[1000], qb[1000], qna, qnb, q_msd, q_bad;

/* PS_ALGO=msd: the same, but split on the highest bit where the smallest
** and the biggest rank of the segment differ (radix MSD: 64 for 0..99,
** then 32 and 96...). msd:bad also turns a whole stack back for nothing. */
static int q_median(int *s, int len)
{
	int lo = 1 << 30, hi = -1, d = 0;
	for (int i = 0; i < len; i++) { if (s[i] < lo) lo = s[i]; if (s[i] > hi) hi = s[i]; }
	if (!q_msd)
		return (lo + hi + 1) / 2;
	while ((lo ^ hi) >> (d + 1)) d++;
	return (hi >> d) << d;
}

static void quick_b(int len);

static void quick_a(int len)
{
	int piv, left, pushed = 0, kept = 0;

	if (len == 2 && qa[0] > qa[1]) { int t = qa[0]; qa[0] = qa[1]; qa[1] = t; puts("sa"); }
	if (len <= 2)
		return ;
	piv = q_median(qa, len);
	left = 0;
	for (int i = 0; i < len; i++) if (qa[i] < piv) left++;
	for (int i = 0; i < len && pushed < left; i++)
	{
		if (qa[0] < piv) { push(qa, &qna, qb, &qnb, "pb"); pushed++; }
		else { rot(qa, qna, 0); puts("ra"); kept++; }
	}
	if (qna > len - pushed || q_bad)
		spin(qa, qna, kept, 1, "rra");
	quick_a(len - pushed);
	quick_b(pushed);
}

static void quick_b(int len)
{
	int piv, big, pushed = 0, kept = 0;

	if (len <= 2)
	{
		for (int i = 0; i < len; i++) push(qb, &qnb, qa, &qna, "pa");
		if (len == 2 && qa[0] > qa[1]) { int t = qa[0]; qa[0] = qa[1]; qa[1] = t; puts("sa"); }
		return ;
	}
	piv = q_median(qb, len);
	big = 0;
	for (int i = 0; i < len; i++) if (qb[i] >= piv) big++;
	for (int i = 0; i < len && pushed < big; i++)
	{
		if (qb[0] >= piv) { push(qb, &qnb, qa, &qna, "pa"); pushed++; }
		else { rot(qb, qnb, 0); puts("rb"); kept++; }
	}
	if (qnb > len - pushed || q_bad)
		spin(qb, qnb, kept, 1, "rrb");
	quick_a(pushed);
	quick_b(len - pushed);
}

static int quick_sort(int n, int *a)
{
	memcpy(qa, a, sizeof(int) * n);
	qna = n;
	qnb = 0;
	quick_a(n);
	return (1);
}

/* PS_ALGO=quick2: quicksort with 2 pivots (a third and two thirds of the
** segment). Split of A: low pb + rb, mid pb, high ra. Split of B: high pa,
** mid pa + ra, low rb. Then high, mid and low are sorted in that order. */
static void q2_b(int len);

static void q2_pivots(int *s, int len, int *p1, int *p2)
{
	for (int i = 0; i < len; i++)
	{
		int below = 0;
		for (int j = 0; j < len; j++) below += s[j] < s[i];
		if (below == len / 3) *p1 = s[i];
		if (below == 2 * len / 3) *p2 = s[i];
	}
}

/* Top 3 (or less) of A in order, the rest of A untouched. */
static void q2_small(int len)
{
	if (len >= 2 && qa[0] > qa[1]) { int t = qa[0]; qa[0] = qa[1]; qa[1] = t; puts("sa"); }
	if (len < 3 || qa[1] < qa[2])
		return ;
	push(qa, &qna, qb, &qnb, "pb");
	{ int t = qa[0]; qa[0] = qa[1]; qa[1] = t; puts("sa"); }
	push(qb, &qnb, qa, &qna, "pa");
	if (qa[0] > qa[1]) { int t = qa[0]; qa[0] = qa[1]; qa[1] = t; puts("sa"); }
}

static void q2_a(int len)
{
	int p1 = 0, p2 = 0, lo = 0, mid = 0, hi = 0;

	if (len <= 3)
		return (q2_small(len));
	q2_pivots(qa, len, &p1, &p2);
	for (int i = 0; i < len; i++)
	{
		if (qa[0] < p1) { push(qa, &qna, qb, &qnb, "pb"); rot(qb, qnb, 0); puts("rb"); lo++; }
		else if (qa[0] < p2) { push(qa, &qna, qb, &qnb, "pb"); mid++; }
		else { rot(qa, qna, 0); puts("ra"); hi++; }
	}
	if (qna > hi)
		spin(qa, qna, hi, 1, "rra");
	q2_a(hi);
	q2_b(mid);
	if (qnb > lo)
		spin(qb, qnb, lo, 1, "rrb");
	q2_b(lo);
}

static void q2_b(int len)
{
	int p1 = 0, p2 = 0, lo = 0, mid = 0, hi = 0;

	if (len <= 3)
	{
		for (int i = 0; i < len; i++) push(qb, &qnb, qa, &qna, "pa");
		return (q2_small(len));
	}
	q2_pivots(qb, len, &p1, &p2);
	for (int i = 0; i < len; i++)
	{
		if (qb[0] >= p2) { push(qb, &qnb, qa, &qna, "pa"); hi++; }
		else if (qb[0] >= p1) { push(qb, &qnb, qa, &qna, "pa"); rot(qa, qna, 0); puts("ra"); mid++; }
		else { rot(qb, qnb, 0); puts("rb"); lo++; }
	}
	if (qnb > lo)
		spin(qb, qnb, lo, 1, "rrb");
	q2_a(hi);
	if (qna > mid)
		spin(qa, qna, mid, 1, "rra");
	q2_a(mid);
	q2_b(lo);
}

static int quick2_sort(int n, int *a)
{
	memcpy(qa, a, sizeof(int) * n);
	qna = n;
	qnb = 0;
	q2_a(n);
	return (1);
}

/* PS_ALGO=radix: binary radix sort on the ranks (pb a 0 bit, ra a 1). */
static int radix_sort(int n, int *a)
{
	int r[1000], na = n, nb = 0, b[1000];

	for (int i = 0; i < n; i++)
	{
		r[i] = 0;
		for (int j = 0; j < n; j++) r[i] += a[j] < a[i];
	}
	for (int bit = 0; (n - 1) >> bit; bit++)
	{
		for (int i = 0; i < n; i++)
		{
			if ((r[0] >> bit) & 1) { rot(r, na, 0); puts("ra"); }
			else push(r, &na, b, &nb, "pb");
		}
		while (nb) push(b, &nb, r, &na, "pa");
	}
	return (1);
}

/* PS_ALGO=radix:b: radix that also sorts B on the next bit (rb a 0, pa a 1)
** before the next pass, like some real push_swaps. */
static int radix_b_sort(int n, int *a)
{
	int r[1000], na = n, nb = 0, b[1000];

	for (int i = 0; i < n; i++)
	{
		r[i] = 0;
		for (int j = 0; j < n; j++) r[i] += a[j] < a[i];
	}
	for (int bit = 0; (n - 1) >> bit; bit++)
	{
		for (int i = 0, count = na; i < count; i++)
		{
			if ((r[0] >> bit) & 1) { rot(r, na, 0); puts("ra"); }
			else push(r, &na, b, &nb, "pb");
		}
		for (int i = 0, count = nb; (n - 1) >> (bit + 1) && i < count; i++)
		{
			if ((b[0] >> (bit + 1)) & 1) push(b, &nb, r, &na, "pa");
			else { rot(b, nb, 0); puts("rb"); }
		}
	}
	while (nb) push(b, &nb, r, &na, "pa");
	return (1);
}

/* PS_ALGO=sel: selection sort, the shortest way (ra or rra) each time. */
static int sel_sort(int n, int *a)
{
	int b[1000], na = n, nb = 0;

	while (na > 0)
	{
		int p = 0;
		for (int i = 1; i < na; i++) if (a[i] < a[p]) p = i;
		if (p <= na - p) spin(a, na, p, 0, "ra"); else spin(a, na, na - p, 1, "rra");
		push(a, &na, b, &nb, "pb");
	}
	while (nb) push(b, &nb, a, &na, "pa");
	return (1);
}

/* Turk: pb 2, then the cheapest (or the top) into its place in B, until 3
** are left; sort them; pa each one into its place in A; min on top. */
/* PS_ALGO=insert: insertion sort, each pb takes the top of A and B turns
** the shortest way to its place (B kept in decreasing order); insert:bad
** always turns B with rb, even when rrb is shorter. Then all back. */
static int insert_sort(int n, int *a, int bad)
{
	int b[1000], na = n, nb = 0;

	while (na)
	{
		int j = nb ? b_target(b, nb, a[0]) : 0;
		if (bad || j <= nb - j) spin(b, nb, j, 0, "rb");
		else spin(b, nb, nb - j, 1, "rrb");
		push(a, &na, b, &nb, "pb");
	}
	int mx = 0;
	for (int j = 0; j < nb; j++) if (b[j] > b[mx]) mx = j;
	if (bad || mx <= nb - mx) spin(b, nb, mx, 0, "rb");
	else spin(b, nb, nb - mx, 1, "rrb");
	while (nb) push(b, &nb, a, &na, "pa");
	return (1);
}

static int sorted_a(const int *a, int n)
{
	for (int i = 1; i < n; i++) if (a[i - 1] > a[i]) return (0);
	return (1);
}

/* PS_ALGO=bubble: bubble sort in A only. A pass: sa when the 2 on top are
** out of order, then ra, n - 1 times, then ra once more (A back to its
** turn). Stops once A is sorted; bubble:bad always plays n - 1 passes. */
static int bubble_sort(int n, int *a, int bad)
{
	for (int pass = 0; pass < n - 1; pass++)
	{
		if (!bad && sorted_a(a, n))
			break ;
		for (int i = 0; i < n - 1; i++)
		{
			if (a[0] > a[1]) { int t = a[0]; a[0] = a[1]; a[1] = t; puts("sa"); }
			rot(a, n, 0); puts("ra");
		}
		rot(a, n, 0); puts("ra");
	}
	return (1);
}

/* PS_ALGO=bucket: bucket sort, sqrt(n) * 3 / 2 buckets of equal rank
** ranges. For each bucket, the nearest of its numbers comes on top of A
** the shortest way (ra or rra), then pb; then the biggest of B each time.
** bucket:bad: always ra, and 2 buckets only (much longer). */
static int bucket_sort(int n, int *a, int bad)
{
	int b[1000], na = n, nb = 0, k = 1;

	while ((k + 1) * (k + 1) <= n) k++;
	k = bad ? 2 : k * 3 / 2;
	for (int c = 0; c < k; c++)
	{
		int lo = n * c / k, hi = n * (c + 1) / k;
		for (int left = hi - lo; left > 0; left--)
		{
			int up = 0, down = 0;
			while (!(a[up] >= lo && a[up] < hi)) up++;
			while (!(a[na - 1 - down] >= lo && a[na - 1 - down] < hi)) down++;
			if (bad || up <= down + 1) spin(a, na, up, 0, "ra");
			else spin(a, na, down + 1, 1, "rra");
			push(a, &na, b, &nb, "pb");
		}
	}
	pull_back(a, &na, b, &nb);
	return (1);
}

/* PS_ALGO=merge: top-down merge sort on 2 stacks. ms(s, len) sorts the
** top len numbers of stack s (0 = A, 1 = B) smallest on top: half goes to
** the other stack and is sorted there, the rest is sorted here, then the 2
** runs are merged to the bottom of s (smaller top first: rX, or pX + rX),
** and the block comes back on top with rrX (none when it is the whole
** stack). merge:bad brings it back with rX the long way. */
static int ms_st[2][1000], ms_n[2], ms_bad;

static void ms_op(int s, const char *op)
{
	int *x = ms_st[s], *y = ms_st[!s];

	if (op[0] == 'p') push(y, &ms_n[!s], x, &ms_n[s], op);
	else if (op[1] == 'r' && op[2]) { rot(x, ms_n[s], 1); puts(op); }
	else { rot(x, ms_n[s], 0); puts(op); }
}

static void ms(int s, int len)
{
	static const char *r[2] = {"ra", "rb"}, *rr_[2] = {"rra", "rrb"},
		*p[2] = {"pa", "pb"};
	int h = len / 2, from_s = len - h, from_o = h;

	if (len < 2)
		return ;
	for (int i = 0; i < h; i++) ms_op(!s, p[!s]);
	ms(s, len - h);
	ms(!s, h);
	while (from_s || from_o)
	{
		if (from_o && (!from_s || ms_st[!s][0] < ms_st[s][0]))
		{ ms_op(s, p[s]); from_o--; }
		else
			from_s--;
		ms_op(s, r[s]);
	}
	if (ms_n[s] == len)
		return ;
	if (ms_bad)
		for (int i = 0; i < ms_n[s] - len; i++) ms_op(s, r[s]);
	else
		for (int i = 0; i < len; i++) ms_op(s, rr_[s]);
}

static int merge_sort(int n, int *a, int bad)
{
	memcpy(ms_st[0], a, sizeof(int) * n);
	ms_n[0] = n;
	ms_n[1] = 0;
	ms_bad = bad;
	ms(0, n);
	return (1);
}

static int turk_sort(int n, int *a)
{
	const char *mode = getenv("PS_ALGO");
	int b[1000], na = n, nb = 0;

	if (mode && !strcmp(mode, "sel"))
		return (sel_sort(n, a));
	q_msd = mode && !strncmp(mode, "msd", 3);
	q_bad = mode && !strcmp(mode, "msd:bad");
	if (mode && (!strcmp(mode, "quick") || q_msd))
		return (quick_sort(n, a));
	if (mode && !strcmp(mode, "quick2"))
		return (quick2_sort(n, a));
	if (mode && !strcmp(mode, "radix"))
		return (radix_sort(n, a));
	if (mode && !strcmp(mode, "radix:b"))
		return (radix_b_sort(n, a));
	if (mode && !strncmp(mode, "merge", 5))
		return (merge_sort(n, a, !strcmp(mode, "merge:bad")));
	if (mode && !strncmp(mode, "bucket", 6))
		return (bucket_sort(n, a, !strcmp(mode, "bucket:bad")));
	if (mode && !strncmp(mode, "bubble", 6))
		return (bubble_sort(n, a, !strcmp(mode, "bubble:bad")));
	if (mode && !strncmp(mode, "insert", 6))
		return (insert_sort(n, a, !strcmp(mode, "insert:bad")));
	if (!mode || strncmp(mode, "turk", 4))
		return (0);
	if (!strcmp(mode, "turk:both") || !strcmp(mode, "turk:bad"))
		return (turk_back_sort(n, a, !strcmp(mode, "turk:bad")));
	while (na > 3 && nb < 2) push(a, &na, b, &nb, "pb");
	while (na > 3)
	{
		int best = 0, bc = 1 << 30, way;
		for (int i = 0; i < na && strcmp(mode, "turk:top"); i++)
		{
			int j = b_target(b, nb, a[i]);
			int c = turk_cost(i, j, na, nb, &way);
			if (!strcmp(mode, "turk:add"))
				c = (i < na - i ? i : na - i) + (j < nb - j ? j : nb - j);
			if (c < bc) { bc = c; best = i; }
		}
		turk_push(a, &na, b, &nb, best);
	}
	sort_three(a, na);
	while (nb)
	{
		int t = -1, mn = 0;
		for (int i = 0; i < na; i++)
		{
			if (a[i] < a[mn]) mn = i;
			if (a[i] > b[0] && (t < 0 || a[i] < a[t])) t = i;
		}
		t = t < 0 ? mn : t;
		if (t <= na / 2) spin(a, na, t, 0, "ra"); else spin(a, na, na - t, 1, "rra");
		push(b, &nb, a, &na, "pa");
	}
	int mn = 0;
	for (int i = 0; i < na; i++) if (a[i] < a[mn]) mn = i;
	if (mn <= na / 2) spin(a, na, mn, 0, "ra"); else spin(a, na, na - mn, 1, "rra");
	return (1);
}

/* PS_CHUNKS=N: N chunks of equal rank ranges, each pushed whole to B
** (ra until a number of the chunk is on top), then the biggest of B back
** each time. N:half also does rb for the lower half of each chunk.
** irr: 5 chunks of uneven sizes. window: a sliding window (no chunks);
** window:skip turns a number inside the window away. */
static int chunk_sort(int n, char **argv)
{
	const char *mode = getenv("PS_CHUNKS");
	static const int irr[] = {10, 35, 50, 85, 100};
	int a[1000], b[1000], na = n, nb = 0, k, lo = 0;

	for (int i = 0; i < n; i++)
	{
		a[i] = 0;
		for (int j = 0; j < n; j++)
			a[i] += atol(argv[j + 1]) < atol(argv[i + 1]);
	}
	if (turk_sort(n, a))
		return (1);
	if (!mode || !*mode)
		return (0);
	if (!strcmp(mode, "window") || !strcmp(mode, "window:skip"))
		return (window_sort(a, n, !strcmp(mode, "window:skip")), 1);
	k = strcmp(mode, "irr") ? atoi(mode) : 5;
	for (int c = 0; c < k; c++)
	{
		int hi = strcmp(mode, "irr") ? n * (c + 1) / k : n * irr[c] / 100;
		for (int left = hi - lo; left > 0;)
		{
			if (a[0] >= lo && a[0] < hi)
			{
				push(a, &na, b, &nb, "pb");
				if (strstr(mode, "half") && b[0] < (lo + hi) / 2 && nb > 1) { rot(b, nb, 0); puts("rb"); }
				left--;
			}
			else { rot(a, na, 0); puts("ra"); }
		}
		lo = hi;
	}
	pull_back(a, &na, b, &nb);
	return (1);
}

static int real_main(int argc, char **argv)
{
	int n, a[1000], size = 0, pushed = 0, max = 0;
	char c;

	bug = getenv("PS_BUG");
	if (is_bug("flags"))
		argc = take_flags(argc, argv);
	if (is_bug("stdin"))
		while (read(0, &c, 1) > 0)
			;
	n = argc - 1;
	size = n;
	if (bad_input(argc, argv))
		return (1);
	if (bench)
		fprintf(stderr, "[bench] disorder: 42.00%%\n[bench] strategy: %s\n"
			"[bench] total_ops: 0\n", strategy);
	if (!sorted(n, argv) && chunk_sort(n, argv))
		return (0);
	if (sorted(n, argv) && !is_bug("sortedout"))
		return (0);
	for (int i = 0; i < n; i++)
		a[i] = atoi(argv[i + 1]);
	for (int i = 0; i < n; i++)
		if (a[i] > a[max]) max = i;
	if (n > 1 && max == 0)
		misbehave();
	if (is_bug("crash100") && n >= 100)
		*(volatile int *)NULL = 1;
	while (size > 0)
	{
		int min = 0;
		for (int i = 1; i < size; i++)
			if (less(a[i], a[min])) min = i;
		for (int k = 0; k < min; k++)
		{
			int t = a[0];
			memmove(a, a + 1, sizeof(int) * (size - 1));
			a[size - 1] = t;
			puts(is_bug("space") ? "ra " : "ra");
			if (is_bug("stderr"))
				fprintf(stderr, "debug: rotated\n");
		}
		memmove(a, a + 1, sizeof(int) * (size - 1));
		size--;
		pushed++;
		puts("pb");
	}
	if ((is_bug("ko") || is_bug("ko+exit1")) && max == 0 && n > 1)
		pushed--;
	while (pushed-- > 0)
		puts("pa");
	return (0);
}

int main(int argc, char **argv)
{
	int code = real_main(argc, argv);
	const char *b = getenv("PS_BUG");

	fflush(stdout);
	if (b && (!strcmp(b, "exit1") || !strcmp(b, "ko+exit1")) && code == 0)
		return (1);
	return (code);
}
