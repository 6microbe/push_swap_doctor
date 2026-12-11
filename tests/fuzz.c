/* Test driver (not part of the norm-checked sources).
** Reads lines "v1 v2 ...|op op ..." and prints "saved best_count same sorted". */
#include <stdio.h>
#include <string.h>
#include "ps_doctor.h"

static int same(const int *ranks, int n, const t_ops *x, const t_ops *y)
{
	t_ps a, b;
	int ok;

	ps_init(&a, ranks, n);
	ps_init(&b, ranks, n);
	replay(&a, x, x->count);
	replay(&b, y, y->count);
	ok = a.a.size == b.a.size && !memcmp(a.a.v, b.a.v, sizeof(int) * a.a.size)
		&& a.b.size == b.b.size && !memcmp(a.b.v, b.b.v, sizeof(int) * a.b.size);
	ps_free(&a);
	ps_free(&b);
	return ok;
}

int main(void)
{
	static char line[1 << 20];
	while (fgets(line, sizeof line, stdin))
	{
		char *bar = strchr(line, '|');
		char *argv[1];
		int *values, *ranks, n;
		t_ops ops = {0};
		t_report r;

		*bar = '\0';
		argv[0] = line;
		n = parse_numbers(1, argv, &values);
		ranks = to_ranks(values, n);
		bar[1 + strcspn(bar + 1, "\n")] = '\0';
		for (char *c = bar + 1; *c; c++)
			if (*c == ' ')
				*c = '\n';
		if (parse_ops(bar + 1, &ops) != 0)
		{
			printf("parse error\n");
			free(values);
			free(ranks);
			ops_free(&ops);
			continue;
		}
		analyze(ranks, n, &ops, &r);
		printf("%d %d %d %d %d\n", r.saved, r.best.count, same(ranks, n, &ops, &r.best),
			r.sorted, r.best.count <= ops.count);
		free(values);
		free(ranks);
		ops_free(&ops);
		report_free(&r);
	}
	return 0;
}
