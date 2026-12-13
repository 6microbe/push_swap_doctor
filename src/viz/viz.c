/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   viz.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include "mlx.h"
#include "viz.h"
#include "xwin.h"

/*
** Every move of a spot turns pink, not only the first one.
*/
static void	mark_wasted(t_viz *v)
{
	int	i;
	int	k;
	int	end;

	i = -1;
	while (++i < v->r->nspots)
	{
		k = v->r->spots[i].index;
		end = k + v->r->spots[i].len;
		if (k < 0)
			k = 0;
		while (k < end && k < v->ops->count)
			v->wasted[k++] = 1;
	}
}

/*
** The window manager wipes the window when it is resized, maximized or
** hidden: draw it again each time, at its new size (MIN_W x MIN_H at
** least, even if the window manager allows less).
*/
static int	on_expose(t_viz *v)
{
	int	w;
	int	h;

	if (x_win_size(v->mlx, v->win, &w, &h))
	{
		if (w < MIN_W)
			w = MIN_W;
		if (h < MIN_H)
			h = MIN_H;
		if (w != v->w || h != v->h)
			new_image(v, w, h);
	}
	render(v);
	return (0);
}

static void	viz_free(t_viz *v)
{
	if (v->img)
		mlx_destroy_image(v->mlx, v->img);
	if (v->win)
		mlx_destroy_window(v->mlx, v->win);
	if (v->mlx)
	{
		mlx_destroy_display(v->mlx);
		free(v->mlx);
	}
	ps_free(&v->ps);
	free(v->wasted);
	free(v->mark);
}

static int	viz_init(t_viz *v)
{
	v->wasted = calloc(v->ops->count + 1, 1);
	if (!v->wasted || !ps_init(&v->ps, v->ranks, v->n))
		return (0);
	mark_wasted(v);
	v->mark_part = -1;
	if (v->r->qk.count)
		v->mark = malloc(sizeof(int) * v->n);
	if (v->r->qk.count && !v->mark)
		return (0);
	if (v->mark)
		memset(v->mark, -1, sizeof(int) * v->n);
	if (v->r->mg.count == 0)
		v->radix = looks_like_radix(v->n, v->ops);
	v->bits = 1;
	while ((v->n - 1) >> v->bits)
		v->bits++;
	v->mlx = mlx_init();
	if (!v->mlx)
		return (0);
	return (viz_window(v));
}

/*
** Opens the window and replays ops. Returns 0 if no window could be opened.
*/
int	viz_open(const int *ranks, int n, const t_ops *ops, const t_report *r)
{
	t_viz	v;

	fflush(stdout);
	memset(&v, 0, sizeof(v));
	v.ranks = ranks;
	v.n = n;
	v.ops = ops;
	v.r = r;
	v.speed = 6;
	if (!viz_init(&v))
	{
		fprintf(stderr, "Error: cannot open a window (use -n without one)\n");
		viz_free(&v);
		return (0);
	}
	v.last_ms = clock_ms();
	render(&v);
	mlx_hook(v.win, 2, 1L << 0, on_key, &v);
	mlx_hook(v.win, 17, 0, on_close, &v);
	mlx_hook(v.win, 12, 1L << 15, on_expose, &v);
	mlx_hook(v.win, 22, 1L << 17, on_expose, &v);
	mlx_loop_hook(v.mlx, on_loop, &v);
	mlx_loop(v.mlx);
	viz_free(&v);
	return (1);
}
