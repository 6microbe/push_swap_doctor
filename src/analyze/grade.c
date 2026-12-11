/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grade.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps_doctor.h"

static void	write_grade(char *out, int points, int pass_only, int ok)
{
	out[2] = '\0';
	if (pass_only)
	{
		out[0] = 'K';
		out[1] = 'O';
		if (ok)
		{
			out[0] = 'O';
			out[1] = 'K';
		}
		return ;
	}
	out[0] = (char)('0' + points);
	out[1] = '/';
	out[2] = '5';
	out[3] = '\0';
}

/*
** Usual evaluation scale. Writes "5/5", "OK", "KO"... in out (4 bytes).
** Returns 0 when there is no scale for n numbers.
*/
int	grade(int n, int count, char *out)
{
	static const int	s100[5] = {700, 900, 1100, 1300, 1500};
	static const int	s500[5] = {5500, 7000, 8500, 10000, 11500};
	const int			*scale;
	int					i;

	if (n == 3)
		write_grade(out, 0, 1, count <= 3);
	if (n == 5)
		write_grade(out, 0, 1, count <= 12);
	if (n == 3 || n == 5)
		return (1);
	if (n != 100 && n != 500)
		return (0);
	scale = s100;
	if (n == 500)
		scale = s500;
	i = 0;
	while (i < 5 && count >= scale[i])
		i++;
	write_grade(out, 5 - i, 0, 0);
	return (1);
}
