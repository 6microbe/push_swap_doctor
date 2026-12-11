/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pixels.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "viz.h"

void	put_pixel(t_viz *v, int x, int y, int color)
{
	if (x < 0 || y < 0 || x >= WIN_W || y >= WIN_H)
		return ;
	*(unsigned int *)(v->addr + y * v->line + x * (v->bpp / 8)) = color;
}

/*
** box = {x, y, width, height}
*/
void	fill_rect(t_viz *v, int *box, int color)
{
	int	x;
	int	y;

	y = box[1];
	while (y < box[1] + box[3])
	{
		x = box[0];
		while (x < box[0] + box[2])
			put_pixel(v, x++, y, color);
		y++;
	}
}
