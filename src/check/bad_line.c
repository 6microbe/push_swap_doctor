/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bad_line.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include "ps_doctor.h"

/*
** One character of a bad line: \r, \t and \0 by name, any other invisible
** or non-ASCII byte as \xNN, so the terminal never runs what push_swap sent.
*/
static void	put_visible(unsigned char c)
{
	if (c == '\r' || c == '\t' || c == NUL_MARK)
		fprintf(stderr, "\\%c", "rt0"[(c == '\t') + 2 * (c == NUL_MARK)]);
	else if (c < 32 || c > 126)
		fprintf(stderr, "\\x%02X", c);
	else
		fputc(c, stderr);
}

/*
** Shows a bad line with its invisible characters, like "sa\r" or "sa ".
*/
void	print_bad_line(const char *text, int line)
{
	const char	*s;
	int			len;
	int			i;

	if (line < 0)
	{
		fprintf(stderr, "Error: out of memory\n");
		return ;
	}
	s = line_at(text, line, &len);
	fprintf(stderr, "Error: line %d is not a push_swap operation: \"", line);
	i = -1;
	while (++i < len && i < 40)
		put_visible(s[i]);
	fprintf(stderr, "\"\n(one operation per line, nothing else)\n");
	if (!strncmp(s, "Error", 5))
		fprintf(stderr, "Error goes on stderr: write(2, \"Error\\n\", 6)\n");
}
