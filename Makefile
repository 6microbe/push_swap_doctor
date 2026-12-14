NAME		= ps_doctor
CC			= cc
# gnu17: MiniLibX declares its callbacks as int (*)(), which C23 (the default
# of GCC 15) reads as int (*)(void).
CFLAGS		= -Wall -Wextra -Werror -std=gnu17
INC			= -Iinclude

SRC			= src/main.c src/check/check.c src/check/bad_line.c src/check/bench.c \
			  src/core/stack.c src/core/apply.c src/core/ops_list.c \
			  src/core/ranks.c src/core/program.c src/core/options.c \
			  src/parse/numbers.c src/parse/ops.c src/parse/read.c \
			  src/parse/explain.c \
			  src/analyze/analyze.c src/analyze/grade.c src/analyze/scale.c src/analyze/pairs.c \
			  src/analyze/pass.c src/analyze/pass_mem.c src/analyze/reduce.c \
			  src/analyze/seg.c src/analyze/chunks.c src/analyze/chunks_cut.c \
			  src/analyze/chunks_ids.c src/analyze/chunks_merge.c \
			  src/analyze/window.c src/analyze/turk.c src/analyze/turk_mem.c src/analyze/bubble.c src/analyze/merge.c src/analyze/merge_close.c src/analyze/turk_cost.c \
			  src/analyze/turk_back.c src/analyze/turk_back_cost.c \
			  src/analyze/select.c src/analyze/quick.c src/analyze/quick_scan.c \
			  src/analyze/quick3.c src/analyze/quick3_scan.c src/analyze/msd.c \
			  src/report/chunks.c src/report/turk.c src/report/strategy.c src/report/why.c src/report/phases.c src/report/bench.c \
			  src/report/report.c src/report/color.c src/report/mix.c \
			  src/report/advice.c src/report/sorted.c \
			  src/batch/batch.c src/batch/batch_run.c src/batch/buffer.c \
			  src/batch/eval.c src/batch/exec.c src/batch/exec_read.c \
			  src/batch/inputs.c src/batch/summary.c src/batch/worst.c \
			  src/batch/config.c src/batch/args.c src/batch/problem.c \
			  src/batch/save.c \
			  src/eval/eval_main.c src/eval/eval_cases.c src/eval/eval_judge.c \
			  src/eval/eval_leaks.c src/eval/eval_save.c
SRC_WIN		= src/viz/viz.c src/viz/draw.c src/viz/pixels.c src/viz/hud.c \
			  src/viz/control.c src/viz/keys.c src/viz/labels.c \
			  src/viz/chunks_hud.c src/viz/turk_hud.c src/viz/insert_hud.c src/viz/bubble_hud.c src/viz/merge_hud.c src/viz/turk_back_hud.c src/viz/why_hud.c src/viz/turk_text.c \
			  src/viz/select_hud.c \
			  src/viz/size.c src/viz/xwin.c \
			  src/viz/quick_hud.c src/viz/quick2_hud.c
SRC_NOWIN	= src/viz_none/viz_none.c

# ---------------------------------------------------------------------------
# The window (MiniLibX + X11) is optional. make picks the first that works:
#   system   the machine has the X11 development files
#   bundled  only the X11 libraries: the headers come from x11/include
#   none     no X11 at all, or MiniLibX could not be downloaded:
#            ps_doctor is built without the window (use -n)
# ---------------------------------------------------------------------------
MLX_DIR		= mlx
MLX_URL		= https://github.com/42Paris/minilibx-linux.git
MLX_COMMIT	= f07d00f07c5c652223f505b526f84dab73cf2598
MLX			= $(MLX_DIR)/libmlx.a
X11_DIR		= x11/include

# The test program really calls X11, so a link that only works on paper
# (static libraries, missing dependencies) is caught here and not later.
X11_PROG	= printf '\043include <X11/Xlib.h>\n\043include <X11/extensions/XShm.h>\nint main(void){Display *d = XOpenDisplay(0); return d ? XShmQueryExtension(d) : 0;}'
X11_SYS		= $(X11_PROG) | $(CC) -x c - -o /dev/null -lXext -lX11 \
			  >/dev/null 2>&1 && echo system
X11_OWN		= $(X11_PROG) | $(CC) -I$(X11_DIR) -x c - -o /dev/null \
			  -l:libXext.so.6 -l:libX11.so.6 >/dev/null 2>&1 && echo bundled
CLEANING	= $(filter clean fclean,$(MAKECMDGOALS))

ifeq ($(CLEANING),)
X11_MODE	:= $(shell ($(X11_SYS)) || ($(X11_OWN)) || echo none)
endif

# MiniLibX is downloaded once, at a fixed version. Without network, no window.
ifneq ($(filter system bundled,$(X11_MODE)),)
# Only that commit, without history, and without what the build does not
# use (.git, test, man): less space taken on the student's session.
MLX_READY	:= $(shell [ -f $(MLX_DIR)/Makefile.mk ] || { rm -rf $(MLX_DIR); \
			  git init -q $(MLX_DIR) >/dev/null 2>&1 \
			  && git -C $(MLX_DIR) fetch -q --depth 1 $(MLX_URL) \
			  $(MLX_COMMIT) >/dev/null 2>&1 \
			  && git -C $(MLX_DIR) -c advice.detachedHead=false \
			  checkout -q FETCH_HEAD >/dev/null 2>&1; \
			  rm -rf $(MLX_DIR)/.git $(MLX_DIR)/test $(MLX_DIR)/man; }; \
			  [ -f $(MLX_DIR)/Makefile.mk ] && echo yes)
ifneq ($(MLX_READY),yes)
X11_MODE	:= none
NO_MLX		:= yes
endif
endif

ifeq ($(X11_MODE),system)
INC			+= -I$(MLX_DIR)
LIBS		= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
MLX_INC		= /usr/include
else ifeq ($(X11_MODE),bundled)
INC			+= -I$(MLX_DIR) -I$(X11_DIR)
LIBS		= -L$(MLX_DIR) -lmlx -l:libXext.so.6 -l:libX11.so.6 -lm
MLX_INC		= ../$(X11_DIR)
endif

ifneq ($(filter system bundled,$(X11_MODE)),)
SRC			+= $(SRC_WIN)
DEPS		= $(MLX)
else
SRC			+= $(SRC_NOWIN)
LIBS		=
DEPS		=
endif

OBJ			= $(SRC:src/%.c=obj/%.o)
# Relinks when the window mode changes between two builds.
MODE_STAMP	= obj/.mode-$(X11_MODE)

all: $(NAME)

$(NAME): $(DEPS) $(OBJ) $(MODE_STAMP)
	$(CC) $(CFLAGS) $(OBJ) $(LIBS) -o $(NAME)
ifeq ($(X11_MODE),system)
	@echo "ps_doctor ready, with the window."
else ifeq ($(X11_MODE),bundled)
	@echo "ps_doctor ready, with the window (X11 headers from x11/include)."
else ifeq ($(NO_MLX),yes)
	@echo "ps_doctor ready, WITHOUT the window: MiniLibX could not be"
	@echo "downloaded (no network?). Use -n, or run make again later."
else
	@echo "ps_doctor ready, WITHOUT the window: no X11 on this machine. Use -n."
endif

obj/%.o: src/%.c include/ps_doctor.h include/viz.h | $(DEPS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(MODE_STAMP):
	@mkdir -p obj
	@rm -f obj/.mode-*
	@touch $@

# Only the library is built: the MiniLibX tests need libbsd.
$(MLX):
	@$(MAKE) -C $(MLX_DIR) -f Makefile.mk CC="$(CC) -std=gnu17" \
		INC=$(MLX_INC) > /dev/null 2>&1 \
		|| $(MAKE) -C $(MLX_DIR) -f Makefile.mk CC="$(CC) -std=gnu17" \
		INC=$(MLX_INC)

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME)

re: fclean
	@$(MAKE) --no-print-directory all

test: $(NAME)
	@sh tests/run_tests.sh

.PHONY: all clean fclean re test
