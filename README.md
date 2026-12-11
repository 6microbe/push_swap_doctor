# push_swap doctor

A checker for your 42 `push_swap`, written in C. It doesn't just say OK or KO: it shows **where** your program wastes moves, and lets you watch the sort in a MiniLibX window.

![viewer](docs/screenshot.png)

## Build

```sh
make        # clones minilibx-linux into mlx/ the first time
```

You need Linux with X11 (`libx11-dev libxext-dev libbsd-dev`), like the 42 machines.

## Check one run

```sh
ARG="4 67 3 87 23"; ./push_swap $ARG | ./ps_doctor $ARG
```

You get:

- whether A is sorted and B is empty (and if not, where it goes wrong)
- the operation count and the usual grade (3, 5, 100 and 500 numbers)
- **wasted moves**: `ra` then `rra`, rotations taken the long way, `ra` + `rb` that could be `rr`, `pb` right before `pa`, moves on an empty stack
- the grade you would get without them

Then a window replays the run. Pink marks on the timeline are the wasted moves.

| Key | Action |
| --- | --- |
| `space` | play / pause |
| `←` `→` | one step back / forward |
| `↑` `↓` | faster / slower |
| `home` `end` | jump to start / end |
| `esc` | quit |

Add `-n` to skip the window (`./ps_doctor -n $ARG`).

Exit code: `0` sorted, `1` not sorted or bad output, `2` bad numbers.

## Test many runs, like the evaluation

```sh
./ps_doctor --batch ./push_swap 100        # 100 random runs of 100 numbers
./ps_doctor --batch ./push_swap 500 20     # 20 runs of 500 numbers
./ps_doctor --batch ./push_swap 5          # every order of 5 numbers (120 runs)
```

It runs your program on each input and reports runs that print `Error`, crash, hang (10 s), leave numbers in B or end unsorted. You get the grade spread, the worst runs with their arguments, and the worst one is saved in `ps_worst.txt` so you can watch it:

```sh
ARG="$(cat ps_worst.txt)"; ./push_swap $ARG | ./ps_doctor $ARG
```

## Tests

```sh
make test               # 21 tests
VALGRIND=1 make test    # same, plus leak check
```

The code follows the 42 Norm (norminette OK).

Web version: https://6microbe.github.io/push_swap-visualizer/
