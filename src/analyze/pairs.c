/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pairs.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "ps_doctor.h"

static int	undo_each_other(int op, int last)
{
	return ((op == PA && last == PB) || (op == PB && last == PA));
}

/*
** One pb pa pair, from op first to op last. Pairs side by side (or one
** inside the other, like pb pb pa pa) become one spot:
** "1096 times in a row" says more than 1096 lines.
*/
static void	add_pair(t_report *r, int first, int last)
{
	t_spot	*s;
	int		end;

	s = NULL;
	if (r->nspots > 0)
		s = &r->spots[r->nspots - 1];
	if (!s || s->kind != SPOT_PAIR || first > s->index + s->len
		|| last + 1 < s->index)
	{
		if (add_spot(r, first, 2, SPOT_PAIR))
			r->spots[r->nspots - 1].len = last - first + 1;
		return ;
	}
	end = s->index + s->len;
	if (last + 1 > end)
		end = last + 1;
	if (first < s->index)
		s->index = first;
	s->len = end - s->index;
	s->saved += 2;
}

/*
** pb then pa (or pa then pb) right after each other move the same number
** back: both can go. Works in place on p->out.
*/
int	remove_push_pairs(t_pass *p)
{
	int	in;
	int	out;

	in = -1;
	out = 0;
	while (++in < p->out.count)
	{
		if (out > 0 && undo_each_other(p->out.op[in], p->out.op[out - 1]))
		{
			out--;
			if (p->r)
				add_pair(p->r, p->origin[out], p->origin[in]);
			continue ;
		}
		p->origin[out] = p->origin[in];
		p->out.op[out++] = p->out.op[in];
	}
	p->out.count = out;
	return (1);
}

int	add_spot(t_report *r, int index, int saved, int kind)
{
	t_spot	*bigger;

	if (r->nspots == r->spots_cap)
	{
		bigger = malloc(sizeof(t_spot) * (r->spots_cap * 2 + 16));
		if (!bigger)
			return (0);
		if (r->nspots)
			memcpy(bigger, r->spots, sizeof(t_spot) * r->nspots);
		free(r->spots);
		r->spots = bigger;
		r->spots_cap = r->spots_cap * 2 + 16;
	}
	r->spots[r->nspots].index = index;
	r->spots[r->nspots].len = saved;
	r->spots[r->nspots].saved = saved;
	r->spots[r->nspots].kind = kind;
	r->nspots++;
	return (1);
}

void	report_free(t_report *r)
{
	ops_free(&r->best);
	free(r->spots);
	r->spots = NULL;
	r->nspots = 0;
	r->spots_cap = 0;
	chunks_free(&r->ch);
	turk_free(&r->tk);
	turk_free(&r->tb);
	quick_free(&r->qk);
	bubble_free(&r->bb);
	merge_free(&r->mg);
}
