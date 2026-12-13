/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   size.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mlx.h"
#include "viz.h"
#include "xwin.h"

/*
** The screen minus a margin, at most the usual size, at least the minimum.
*/
static int	fit(int screen, int margin, int usual, int least)
{
	int	size;

	size = screen - margin;
	if (size > usual)
		size = usual;
	if (size < least)
		size = least;
	return (size);
}

/*
** Where things go, for a window of w x h: two stacks side by side, the
** timeline 80 pixels from the bottom.
*/
static void	set_layout(t_viz *v, int w, int h)
{
	v->w = w;
	v->h = h;
	v->half_w = (w - 40) / 2;
	v->line_y = h - 80;
	v->area_h = v->line_y - 30 - TOP;
}

/*
** A new image of w x h, drawn on from now on. The old one stays when
** there is no memory for it.
*/
int	new_image(t_viz *v, int w, int h)
{
	void	*img;
	char	*addr;
	int		endian;

	img = mlx_new_image(v->mlx, w, h);
	if (!img)
		return (0);
	addr = mlx_get_data_addr(img, &v->bpp, &v->line, &endian);
	if (!addr)
	{
		mlx_destroy_image(v->mlx, img);
		return (0);
	}
	if (v->img)
		mlx_destroy_image(v->mlx, v->img);
	v->img = img;
	v->addr = addr;
	set_layout(v, w, h);
	return (1);
}

/*
** A window that fits the screen (WIN_W x WIN_H at most), which can then
** be resized.
*/
int	viz_window(t_viz *v)
{
	int	w;
	int	h;

	w = WIN_W;
	h = WIN_H;
	mlx_get_screen_size(v->mlx, &w, &h);
	w = fit(w, 80, WIN_W, MIN_W);
	h = fit(h, 100, WIN_H, MIN_H);
	v->win = mlx_new_window(v->mlx, w, h, "push_swap doctor");
	if (!v->win)
		return (0);
	x_allow_resize(v->mlx, v->win, MIN_W, MIN_H);
	return (new_image(v, w, h));
}
