/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <sys/time.h>
#include "ps_doctor.h"

/*
** A whole number from 1 to 9999, digits only. Returns 0 on bad input.
*/
int	parse_count(const char *s, int *out)
{
	int	i;

	*out = 0;
	i = 0;
	while (s[i] >= '0' && s[i] <= '9' && i < 4)
		*out = *out * 10 + (s[i++] - '0');
	return (i > 0 && s[i] == '\0' && *out > 0);
}

/*
** Seconds a run may last: PS_DOCTOR_TIMEOUT, or TIMEOUT_S by default.
*/
int	timeout_s(void)
{
	const char	*env;
	int			value;

	env = getenv("PS_DOCTOR_TIMEOUT");
	if (env && parse_count(env, &value))
		return (value);
	return (TIMEOUT_S);
}

/*
** The time now, in milliseconds.
*/
long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000);
}
