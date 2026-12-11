NAME		= ps_doctor
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
MLX_DIR		= mlx
MLX_URL		= https://github.com/42Paris/minilibx-linux.git
MLX			= $(MLX_DIR)/libmlx.a
INC			= -Iinclude -I$(MLX_DIR)

# The window needs X11 headers (libx11-dev / libX11-devel). Without them,
# ps_doctor is built without the window: everything else still works.
X11_TEST	= printf '\043include <X11/Xlib.h>\n\043include <X11/extensions/XShm.h>\nint main(void){return 0;}' \
			  | $(CC) -x c - -o /dev/null -lXext -lX11 >/dev/null 2>&1 && echo yes
WINDOW		?= $(shell $(X11_TEST))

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
			  src/batch/config.c

ifeq ($(WINDOW),yes)
SRC			+= src/viz/viz.c src/viz/draw.c src/viz/pixels.c src/viz/hud.c \
			  src/viz/control.c src/viz/keys.c
LIBS		= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
DEPS		= $(MLX)
else
SRC			+= src/viz_none/viz_none.c
LIBS		=
DEPS		=
endif

OBJ			= $(SRC:src/%.c=obj/%.o)

all: $(NAME)

$(NAME): $(DEPS) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBS) -o $(NAME)
ifneq ($(WINDOW),yes)
	@echo "Note: X11 headers not found, built without the window (-n mode only)."
endif

obj/%.o: src/%.c include/ps_doctor.h include/viz.h | $(DEPS)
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
