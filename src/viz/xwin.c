/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xwin.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "mlx_int.h"
#include "xwin.h"

/*
** What the MiniLibX does not offer: kept apart, since its inner header
** does not mix with mlx.h.
** The MiniLibX locks the window size: unlock it, down to min_w x min_h.
*/
void	x_allow_resize(void *mlx, void *win, int min_w, int min_h)
{
	XSizeHints	hints;

	memset(&hints, 0, sizeof(hints));
	hints.flags = PMinSize;
	hints.min_width = min_w;
	hints.min_height = min_h;
	XSetWMNormalHints(((t_xvar *)mlx)->display,
		((t_win_list *)win)->window, &hints);
}

/*
** The size of the window now. Returns 0 when it cannot be read.
*/
int	x_win_size(void *mlx, void *win, int *w, int *h)
{
	XWindowAttributes	a;

	if (!XGetWindowAttributes(((t_xvar *)mlx)->display,
			((t_win_list *)win)->window, &a))
		return (0);
	*w = a.width;
	*h = a.height;
	return (1);
}
