NAME		= ps_doctor
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
MLX_DIR		= mlx
MLX_URL		= https://github.com/42Paris/minilibx-linux.git
MLX			= $(MLX_DIR)/libmlx.a
INC			= -Iinclude -I$(MLX_DIR)
LIBS		= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lbsd

SRC			= src/main.c \
			  src/core/stack.c src/core/apply.c src/core/ops_list.c \
			  src/core/ranks.c \
			  src/parse/numbers.c src/parse/ops.c \
			  src/analyze/analyze.c src/analyze/grade.c src/analyze/pairs.c \
			  src/analyze/pass.c src/analyze/pass_mem.c src/analyze/reduce.c \
			  src/analyze/seg.c \
			  src/report/report.c \
			  src/batch/batch.c src/batch/batch_run.c src/batch/buffer.c \
			  src/batch/eval.c src/batch/exec.c src/batch/exec_read.c \
			  src/batch/inputs.c src/batch/summary.c src/batch/worst.c \
			  src/batch/config.c \
			  src/viz/viz.c src/viz/draw.c src/viz/pixels.c src/viz/hud.c \
			  src/viz/control.c src/viz/keys.c
OBJ			= $(SRC:src/%.c=obj/%.o)

all: $(NAME)

$(NAME): $(MLX) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBS) -o $(NAME)

obj/%.o: src/%.c include/ps_doctor.h include/viz.h | $(MLX)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(MLX):
	@if [ ! -d $(MLX_DIR) ]; then git clone --depth 1 $(MLX_URL) $(MLX_DIR); fi
	@$(MAKE) -C $(MLX_DIR) > /dev/null 2>&1 || $(MAKE) -C $(MLX_DIR)

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME)

re: fclean all

test: $(NAME)
	@sh tests/run_tests.sh

.PHONY: all clean fclean re test
