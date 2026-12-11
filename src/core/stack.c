/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

int	ps_init(t_ps *ps, const int *values, int n)
{
	ps->n = n;
	ps->a.v = malloc(sizeof(int) * (n + 1));
	ps->b.v = malloc(sizeof(int) * (n + 1));
	if (!ps->a.v || !ps->b.v)
	{
		ps_free(ps);
		return (0);
	}
	memcpy(ps->a.v, values, sizeof(int) * n);
	ps->a.size = n;
	ps->b.size = 0;
	return (1);
}

void	ps_free(t_ps *ps)
{
	free(ps->a.v);
	free(ps->b.v);
	ps->a.v = NULL;
	ps->b.v = NULL;
}

int	swap_top(t_stack *s)
{
	int	tmp;

	if (s->size < 2)
		return (0);
	tmp = s->v[0];
	s->v[0] = s->v[1];
	s->v[1] = tmp;
	return (1);
}

int	push_top(t_stack *from, t_stack *to)
{
	if (from->size == 0)
		return (0);
	memmove(to->v + 1, to->v, sizeof(int) * to->size);
	to->v[0] = from->v[0];
	to->size++;
	from->size--;
	memmove(from->v, from->v + 1, sizeof(int) * from->size);
	return (1);
}

int	rotate(t_stack *s, int reverse)
{
	int	tmp;

	if (s->size < 2)
		return (0);
	if (!reverse)
	{
		tmp = s->v[0];
		memmove(s->v, s->v + 1, sizeof(int) * (s->size - 1));
		s->v[s->size - 1] = tmp;
		return (1);
	}
	tmp = s->v[s->size - 1];
	memmove(s->v + 1, s->v, sizeof(int) * (s->size - 1));
	s->v[0] = tmp;
	return (1);
}
