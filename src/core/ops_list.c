/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

const char	*op_name(int op)
{
	static const char	*names[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb",
		"ra", "rb", "rr", "rra", "rrb", "rrr"};

	if (op < 0 || op >= OP_COUNT)
		return ("?");
	return (names[op]);
}

int	ops_push(t_ops *ops, int op)
{
	char	*bigger;
	int		cap;

	if (ops->count == ops->cap)
	{
		cap = ops->cap * 2 + 64;
		bigger = malloc(cap);
		if (!bigger)
			return (0);
		if (ops->count)
			memcpy(bigger, ops->op, ops->count);
		free(ops->op);
		ops->op = bigger;
		ops->cap = cap;
	}
	ops->op[ops->count++] = (char)op;
	return (1);
}

void	ops_free(t_ops *ops)
{
	free(ops->op);
	ops->op = NULL;
	ops->count = 0;
	ops->cap = 0;
}

/*
** Puts back the start position, then applies the first `upto` ops.
*/
int	replay(t_ps *ps, const t_ops *ops, int upto)
{
	int	i;

	i = 0;
	while (i < upto && i < ops->count)
		apply_op(ps, ops->op[i++]);
	return (i);
}

int	ops_copy(t_ops *dst, const t_ops *src)
{
	int	i;

	dst->op = NULL;
	dst->count = 0;
	dst->cap = 0;
	i = 0;
	while (i < src->count)
		if (!ops_push(dst, src->op[i++]))
			return (0);
	return (1);
}
