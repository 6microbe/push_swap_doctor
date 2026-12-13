/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include "ps_doctor.h"

/*
** av for execve: path, then each number as its own argument.
** All the numbers live in one block, av[1]: free(av[1]) then free(av).
*/
/*
** argv of push_swap: its options first, then the numbers. One block,
** freed with a single free().
*/
char	**build_argv(const char *path, const int *values, int n)
{
	char	**av;
	char	*text;
	int		f;
	int		i;

	av = malloc(sizeof(char *) * (n + MAX_FLAGS + 2) + 12 * (n + 1));
	if (!av)
		return (NULL);
	text = (char *)(av + n + MAX_FLAGS + 2);
	av[0] = (char *)path;
	f = put_flags(av, 0);
	i = -1;
	while (++i < n)
	{
		av[f + i + 1] = text + 12 * i;
		snprintf(av[f + i + 1], 12, "%d", values[i]);
	}
	av[f + n + 1] = NULL;
	return (av);
}

static char	*join_path(const char *dir, int len, const char *name)
{
	char	*full;

	full = malloc(len + strlen(name) + 2);
	if (!full)
		return (NULL);
	memcpy(full, dir, len);
	full[len] = '/';
	strcpy(full + len + 1, name);
	return (full);
}

/*
** Full path of a program found in $PATH (to free), or NULL.
*/
char	*find_in_path(const char *name)
{
	const char	*dirs;
	char		*full;
	int			len;

	dirs = getenv("PATH");
	while (dirs && *dirs)
	{
		len = 0;
		while (dirs[len] && dirs[len] != ':')
			len++;
		full = join_path(dirs, len, name);
		if (full && len > 0 && access(full, X_OK) == 0 && !is_folder(full))
			return (full);
		free(full);
		dirs += len + (dirs[len] == ':');
	}
	return (NULL);
}

int	is_folder(const char *path)
{
	struct stat	st;

	return (stat(path, &st) == 0 && S_ISDIR(st.st_mode));
}

/*
** Writes the options in av from av[1]. Returns how many: the numbers go
** after them. With copy, each one is a strdup (freed with free_argv).
*/
int	put_flags(char **av, int copy)
{
	t_opts	*o;
	int		i;

	o = options();
	i = -1;
	while (++i < o->count)
	{
		av[i + 1] = o->flags[i];
		if (copy)
			av[i + 1] = strdup(o->flags[i]);
		if (!av[i + 1])
			return (-1);
	}
	return (o->count);
}
