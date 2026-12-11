/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   viz_none.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "ps_doctor.h"

/*
** Built without MiniLibX (no X11 headers on this machine): no window.
*/
int	viz_open(const int *ranks, int n, const t_ops *ops, const t_report *r)
{
	(void)ranks;
	(void)n;
	(void)ops;
	(void)r;
	fprintf(stderr, "No window: ps_doctor was built without MiniLibX "
		"(X11 headers missing). Use -n to hide this message.\n");
	return (0);
}
