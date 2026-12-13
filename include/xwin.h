/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xwin.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:00:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/12 10:00:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef XWIN_H
# define XWIN_H

void	x_allow_resize(void *mlx, void *win, int min_w, int min_h);
int		x_win_size(void *mlx, void *win, int *w, int *h);

#endif
