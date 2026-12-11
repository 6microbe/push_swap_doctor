/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   control.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <sys/time.h>
#include "mlx.h"
#include "viz.h"

long	clock_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000);
}

int	ops_per_second(int speed)
{
	int	ops;

	ops = 1;
	while (speed-- > 1)
		ops *= 2;
	return (ops);
}

/*
** Going back is done by replaying from the start.
*/
int	seek(t_viz *v, int target)
{
	if (target < 0)
		target = 0;
	if (target > v->ops->count)
		target = v->ops->count;
	if (target < v->index)
	{
		ps_free(&v->ps);
		if (!ps_init(&v->ps, v->ranks, v->n))
			return (on_close(v));
		v->index = 0;
	}
	while (v->index < target)
		apply_op(&v->ps, v->ops->op[v->index++]);
	return (0);
}

int	on_close(t_viz *v)
{
	mlx_loop_end(v->mlx);
	return (0);
}

int	on_loop(t_viz *v)
{
	long	now;
	int		steps;

	usleep(4000);
	now = clock_ms();
	if (!v->playing || v->index >= v->ops->count)
	{
		v->last_ms = now;
		v->playing = v->playing && v->index < v->ops->count;
		return (0);
	}
	steps = (now - v->last_ms) * ops_per_second(v->speed) / 1000;
	if (steps <= 0)
		return (0);
	v->last_ms = now;
	seek(v, v->index + steps);
	render(v);
	return (0);
}
