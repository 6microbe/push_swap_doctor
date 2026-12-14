/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   viz.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 6microbe <6microbe@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:20:00 by 6microbe          #+#    #+#             */
/*   Updated: 2026/12/11 15:20:00 by 6microbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VIZ_H
# define VIZ_H

# include "ps_doctor.h"

# define WIN_W 1280
# define WIN_H 800
# define TOP 88
# define HUD_X 20
# define HUD_Y 55
# define LABEL_Y 78
# define MIN_W 800
# define MIN_H 480
# define LABEL_ROOM 13
# define BG 0x101014
# define C_TEXT 0xE6E6E6
# define C_DIM 0x8A8A96
# define C_WASTE 0xFF4FA3
# define C_DONE 0x4FD18B
# define K_ESC 65307
# define K_SPACE 32
# define K_LEFT 65361
# define K_UP 65362
# define K_RIGHT 65363
# define K_DOWN 65364
# define K_HOME 65360
# define K_END 65367
# define MAX_SPEED 14
# define LABEL_MAX 44
# define CHAR_W 6
# define C_BIT 0xFFD84A
# define C_WIN 0x2EC4B6
# define C_OUT 0x34343F
# define C_PLACE 0xFFFFFF
# define C_STAY 0x5A6A9A
# define C_MID 0xA87CF5
# define C_HIGH 0xFF9F43

typedef struct s_viz
{
	void			*mlx;
	void			*win;
	void			*img;
	char			*addr;
	int				bpp;
	int				line;
	const int		*ranks;
	int				n;
	const t_ops		*ops;
	const t_report	*r;
	char			*wasted;
	t_ps			ps;
	int				index;
	int				playing;
	int				speed;
	long			last_ms;
	int				radix;
	int				bits;
	int				bit;
	int				w;
	int				h;
	int				half_w;
	int				area_h;
	int				line_y;
	int				*mark;
	int				mark_part;
}	t_viz;

void	put_pixel(t_viz *v, int x, int y, int color);
void	fill_rect(t_viz *v, int *box, int color);
void	render(t_viz *v);
void	draw_hud(t_viz *v);
int		seek(t_viz *v, int target);
int		on_key(int key, t_viz *v);
int		on_close(t_viz *v);
int		on_loop(t_viz *v);
long	clock_ms(void);
void	draw_labels(t_viz *v, int text);
int		radix_bit(t_viz *v);
int		chunk_color(int id);
void	draw_chunks(t_viz *v);
void	draw_no_chunks(t_viz *v);
int		stack_color(t_viz *v, int rank, int in_a);
int		turk_color(t_viz *v, int rank, int in_a);
int		turk_next(const t_turk *t, int index);
void	turk_text(char *buf, const t_turk *t, int k, int back);
int		cur_part(const t_quick *q, int index);
void	mark_part(t_viz *v, int k);
int		quick2_color(t_viz *v, int rank, int k);
int		draw_quick2(t_viz *v);
int		back_color(t_viz *v, int rank, int in_a);
int		draw_back(t_viz *v);
int		draw_insert(t_viz *v);
int		bubble_color(t_viz *v, int rank, int in_a);
void	draw_bubble(t_viz *v);
int		merge_color(t_viz *v, int rank, int in_a);
void	draw_merge(t_viz *v);
int		select_color(t_viz *v, int rank, int in_a);
void	draw_select(t_viz *v);
int		viz_window(t_viz *v);
int		quick_color(t_viz *v, int rank, int in_a);
void	draw_quick(t_viz *v);
int		new_image(t_viz *v, int w, int h);
void	draw_turk(t_viz *v);
int		bar_color(t_viz *v, int rank);
int		text_on_bar(t_viz *v, int rank, int in_a);
int		ops_per_second(int speed);

#endif
