NAME		= ps_doctor
CC			= cc
# gnu17: MiniLibX declares its callbacks as int (*)(), which C23 (the default
# of GCC 15) reads as int (*)(void).
CFLAGS		= -Wall -Wextra -Werror -std=gnu17
MLX_DIR		= mlx
MLX_URL		= https://github.com/42Paris/minilibx-linux.git
MLX			= $(MLX_DIR)/libmlx.a
INC			= -Iinclude -I$(MLX_DIR)

# The window needs the X11 headers. If the machine does not have them (no
# libx11-dev / libX11-devel and no sudo), the copy in x11/include is used with
# the X11 libraries already installed. If even those are missing, ps_doctor
# is built without the window: everything else still works.
X11_DIR		= x11/include
X11_PROG	= printf '\043include <X11/Xlib.h>\n\043include <X11/extensions/XShm.h>\nint main(void){return 0;}'
X11_SYS		= $(X11_PROG) | $(CC) -x c - -o /dev/null -lXext -lX11 \
			  >/dev/null 2>&1 && echo system
X11_OWN		= $(X11_PROG) | $(CC) -I$(X11_DIR) -x c - -o /dev/null \
			  -l:libXext.so.6 -l:libX11.so.6 >/dev/null 2>&1 && echo bundled
X11_MODE	:= $(shell ($(X11_SYS)) || ($(X11_OWN)))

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

ifeq ($(X11_MODE),system)
LIBS		= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
MLX_INC		= /usr/include
else ifeq ($(X11_MODE),bundled)
INC			+= -I$(X11_DIR)
LIBS		= -L$(MLX_DIR) -lmlx -l:libXext.so.6 -l:libX11.so.6 -lm
MLX_INC		= $(CURDIR)/$(X11_DIR)
else
X11_MODE	:= none
endif

ifeq ($(X11_MODE),none)
SRC			+= src/viz_none/viz_none.c
LIBS		=
DEPS		=
else
SRC			+= src/viz/viz.c src/viz/draw.c src/viz/pixels.c src/viz/hud.c \
			  src/viz/control.c src/viz/keys.c
DEPS		= $(MLX)
endif

# Only the library is built (not the MiniLibX tests, which need libbsd).
MLX_MAKE	= $(MAKE) -C $(MLX_DIR) -f Makefile.mk CC="$(CC) -std=gnu17" \
			  INC=$(MLX_INC)

OBJ			= $(SRC:src/%.c=obj/%.o)

all: $(NAME)

$(NAME): $(DEPS) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBS) -o $(NAME)
ifeq ($(X11_MODE),bundled)
	@echo "Note: no X11 headers on this machine, built the window with x11/include."
else ifeq ($(X11_MODE),none)
	@echo "Note: no X11 libraries found, built without the window (-n mode only)."
endif

obj/%.o: src/%.c include/ps_doctor.h include/viz.h | $(DEPS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(MLX):
	@if [ ! -d $(MLX_DIR) ]; then git clone --depth 1 $(MLX_URL) $(MLX_DIR); fi
	@$(MLX_MAKE) > /dev/null 2>&1 || $(MLX_MAKE)

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME)

re: fclean all

test: $(NAME)
	@sh tests/run_tests.sh

.PHONY: all clean fclean re test
