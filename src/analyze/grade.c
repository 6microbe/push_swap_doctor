/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grade.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/14 15:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "ps_doctor.h"

/*
** Scale of the old subject: 5/5 under 700 (100 numbers) or 5500 (500),
** then one point less at each step.
*/
static int	old_points(int n, int count)
{
	static const int	s100[5] = {700, 900, 1100, 1300, 1500};
	static const int	s500[5] = {5500, 7000, 8500, 10000, 11500};
	const int			*scale;
	int					i;

	scale = s100;
	if (n == 500)
		scale = s500;
	i = 0;
	while (i < 5 && count >= scale[i])
		i++;
	return (5 - i);
}

/*
** Writes the grade in out (GRADE_LEN bytes): "excellent", "good", "pass"
** or "fail" (new subject), "5/5" to "0/5" (old one, --old-scale), and
** "OK" or "KO" for 3 and 5 numbers (at most 3 and 12 operations).
** Returns 0 when there is no scale for n numbers.
*/
int	grade(int n, int count, char *out)
{
	if (n == 3 || n == 5)
	{
		if (count <= 3 + 9 * (n == 5))
			snprintf(out, GRADE_LEN, "OK");
		else
			snprintf(out, GRADE_LEN, "KO");
		return (1);
	}
	if (n != 100 && n != 500)
		return (0);
	if (options()->old_scale)
		snprintf(out, GRADE_LEN, "%d/5", old_points(n, count));
	else
		snprintf(out, GRADE_LEN, "%s", new_name(new_tier(n, count)));
	return (1);
}

/*
** Which scale the grades follow, for the report.
*/
const char	*scale_text(void)
{
	if (options()->old_scale)
		return ("old subject, 5/5 scale");
	return ("new subject: excellent, good, pass");
}
