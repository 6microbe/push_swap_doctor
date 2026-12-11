/* A small push_swap for the tests (selection sort).
** PS_BUG makes it misbehave, to check that ps_doctor catches it:
**   error, crash, hang, ko, close  when the first number is the biggest
**   overflow  compares with a - b, wrong on big numbers
**   space     prints "ra " with a trailing space
**   stderr    prints debug text on stderr (still a correct program)
**   stdin     tries to read stdin first (still a correct program) */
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
	if (is_bug("close")) { puts("ra"); fflush(stdout); close(1); for (;;) pause(); }
}

int main(int argc, char **argv)
{
	int n = argc - 1, a[1000], size = n, pushed = 0, max = 0;
	char c;

	bug = getenv("PS_BUG");
	if (is_bug("stdin"))
		while (read(0, &c, 1) > 0)
			;
	for (int i = 0; i < n; i++)
		a[i] = atoi(argv[i + 1]);
	for (int i = 0; i < n; i++)
		if (a[i] > a[max]) max = i;
	if (n > 1 && max == 0)
		misbehave();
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
