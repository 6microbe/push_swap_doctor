/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mlx.h"
#include "viz.h"

static void	move(t_viz *v, int key)
{
	v->playing = 0;
	if (key == K_LEFT)
		seek(v, v->index - 1);
	else if (key == K_RIGHT)
		seek(v, v->index + 1);
	else if (key == K_HOME)
		seek(v, 0);
	else
		seek(v, v->ops->count);
}

int	on_key(int key, t_viz *v)
{
	if (key == K_ESC)
		return (on_close(v));
	if (key == K_SPACE)
	{
		if (v->index >= v->ops->count)
			seek(v, 0);
		v->playing = !v->playing;
	}
	else if (key == K_UP && v->speed < MAX_SPEED)
		v->speed++;
	else if (key == K_DOWN && v->speed > 1)
		v->speed--;
	else if (key == K_LEFT || key == K_RIGHT || key == K_HOME || key == K_END)
		move(v, key);
	else
		return (0);
	v->last_ms = clock_ms();
	render(v);
	return (0);
}
