/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scale.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/14 15:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

/*
** Scale of the new subject (version 1.0.0, part 6.6): under the limit of
** tier t (0 excellent, 1 good, 2 pass) for 100 or 500 numbers.
*/
int	new_limit(int n, int t)
{
	static const int	s100[3] = {700, 1500, 2000};
	static const int	s500[3] = {5500, 8000, 12000};

	if (n == 500)
		return (s500[t]);
	return (s100[t]);
}

const char	*new_name(int t)
{
	static const char	*names[4] = {"excellent", "good", "pass", "fail"};

	return (names[t]);
}

/*
** 0 excellent, 1 good, 2 pass, 3 fail.
*/
int	new_tier(int n, int count)
{
	int	t;

	t = 0;
	while (t < 3 && count >= new_limit(n, t))
		t++;
	return (t);
}

/*
** The best grade of the scale in use: what the advice aims at.
*/
const char	*top_grade(void)
{
	if (options()->old_scale)
		return ("5/5");
	return ("excellent");
}

/*
** The next grade to reach for 100 or 500 numbers, with its name. 0 when
** count already has the best one. The old scale only aims at 5/5.
*/
int	next_target(int n, int count, const char **name)
{
	int	t;

	*name = top_grade();
	if (options()->old_scale)
	{
		if (count < new_limit(n, 0))
			return (0);
		return (new_limit(n, 0));
	}
	t = new_tier(n, count);
	if (t == 0)
		return (0);
	*name = new_name(t - 1);
	return (new_limit(n, t - 1));
}
