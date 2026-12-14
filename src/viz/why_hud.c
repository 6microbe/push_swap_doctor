/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   why_hud.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/14 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "mlx.h"
#include "viz.h"

/*
** Another sort found draws its own line at the same place: radix, Turk
** (either way), insertion, selection, bubble, merge sort or quicksort.
*/
static int	other_line(const t_viz *v)
{
	const t_report	*r;

	r = v->r;
	return (v->radix || r->tk.count || r->tb.count || r->sel.count
		|| r->bb.passes || r->mg.count || r->qk.count);
}

/*
** "chunks not detected: why - whether it is a mistake", when push_swap
** said it sorts by chunks (or --medium), like the report. Not over the
** line of another sort found: the report still has both.
*/
void	draw_no_chunks(t_viz *v)
{
	char		why[96];
	char		buf[192];
	const char	*mistake;

	if (v->r->ch.pushed < 0 || other_line(v))
		return ;
	mistake = chunks_why(&v->r->ch, why, sizeof(why));
	snprintf(buf, sizeof(buf), "chunks not detected: %s - %s", why, mistake);
	mlx_string_put(v->mlx, v->win, HUD_X, HUD_Y, C_DIM, buf);
}
