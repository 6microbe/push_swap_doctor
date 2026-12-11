/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pass_mem.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

int	pass_init(t_pass *p, const int *ranks, int n, int count)
{
	p->out.op = NULL;
	p->out.count = 0;
	p->out.cap = 0;
	p->seg.na = 0;
	p->seg.nb = 0;
	p->seg.count = 0;
	p->seg.start = 0;
	p->seg.a = malloc(count + 1);
	p->seg.b = malloc(count + 1);
	p->seg.orig = malloc(count + 1);
	p->origin = malloc(sizeof(int) * (count + 1));
	p->ps.a.v = NULL;
	p->ps.b.v = NULL;
	if (!p->seg.a || !p->seg.b || !p->seg.orig || !p->origin
		|| !ps_init(&p->ps, ranks, n))
	{
		pass_free(p);
		return (0);
	}
	return (1);
}

void	pass_free(t_pass *p)
{
	free(p->seg.a);
	free(p->seg.b);
	free(p->seg.orig);
	free(p->origin);
	ps_free(&p->ps);
	ops_free(&p->out);
}
