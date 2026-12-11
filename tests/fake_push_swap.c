/* A small push_swap for tests (selection sort). PS_BUG=error|crash|ko|hang
** makes it misbehave when the first number is the biggest one. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv)
{
	int n = argc - 1, a[1000], size = n, pushed = 0, max = 0;
	const char *bug = getenv("PS_BUG");

	for (int i = 0; i < n; i++)
		a[i] = atoi(argv[i + 1]);
	for (int i = 0; i < n; i++)
		if (a[i] > a[max]) max = i;
	if (bug && n > 1 && max == 0)
	{
		if (!strcmp(bug, "error")) { write(2, "Error\n", 6); return 1; }
		if (!strcmp(bug, "crash")) { int *p = NULL; return *p; }
		if (!strcmp(bug, "hang")) { puts("ra"); fflush(stdout); for (;;) pause(); }
	}
	while (size > 0)
	{
		int min = 0;
		for (int i = 1; i < size; i++)
			if (a[i] < a[min]) min = i;
		for (int k = 0; k < min; k++)
		{
			int t = a[0];
			memmove(a, a + 1, sizeof(int) * (size - 1));
			a[size - 1] = t;
			puts("ra");
		}
		memmove(a, a + 1, sizeof(int) * (size - 1));
		size--;
		pushed++;
		puts("pb");
	}
	if (bug && !strcmp(bug, "ko") && max == 0 && n > 1)
		pushed--;
	while (pushed-- > 0)
		puts("pa");
	return 0;
}
