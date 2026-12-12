/* A small push_swap for the tests (selection sort).
** PS_BUG makes it misbehave, to check that ps_doctor catches it:
**   error, crash, hang, ko, close  when the first number is the biggest
**   crash100  crashes on 100 numbers or more
**   overflow  compares with a - b, wrong on big numbers
**   space     prints "ra " with a trailing space
**   stderr    prints debug text on stderr (still a correct program)
**   stdin     tries to read stdin first (still a correct program)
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

int main(int argc, char **argv)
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
	if (is_bug("ko") && max == 0 && n > 1)
		pushed--;
	while (pushed-- > 0)
		puts("pa");
	return (0);
}
