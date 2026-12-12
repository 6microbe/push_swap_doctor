#!/bin/bash
# Full battery of push_swap_doctor, to run before each release.
#   tests/run_all.sh [path/to/push_swap]     (default: ../push_swap/push_swap)
# FULL=1 also runs make test under valgrind (slow, about 2 min).
# Needs: make, cc, python3. Optional: valgrind, norminette.

cd "$(dirname "$0")/.." || exit 1
PS=${1:-../push_swap/push_swap}
TMP=$(mktemp -d)
trap 'chmod -R u+w "$TMP"; rm -rf "$TMP"' EXIT
unset DEBUGINFOD_URLS NO_COLOR
pass=0; fail=0; skip=0

ok()   { pass=$((pass + 1)); printf "  \033[32mOK\033[0m  %s\n" "$1"; }
ko()   { fail=$((fail + 1)); printf "  \033[31mKO\033[0m  %s\n" "$1"; }
sk()   { skip=$((skip + 1)); printf "  \033[33m--\033[0m  %s (skipped: %s)\n" "$1" "$2"; }
part() { printf "\n\033[35m%s\033[0m\n" "$1"; }

# t NAME CODE PATTERN COMMAND: runs COMMAND in a shell; CODE "-" = any
t() {
	out=$(eval "$4" 2>&1)
	got=$?
	if { [ "$2" = - ] || [ "$got" = "$2" ]; } \
		&& printf "%s" "$out" | grep -q -- "$3"; then
		ok "$1"
	else
		ko "$1 (exit $got, wanted $2, pattern: $3)"
		printf "%s\n" "$out" | head -5 | sed 's/^/        | /'
	fi
}

rand() { python3 -c "import random,sys; print(*random.sample(range(-2**31, 2**31), int(sys.argv[1])))" "$1"; }

# same NAME ARGS...: ps_doctor and the independent checker agree
same() {
	name=$1; shift
	"$PS" "$@" > "$TMP/ops" 2>/dev/null
	ref=$(python3 tests/ref_checker.py "$@" < "$TMP/ops")
	got=$(./ps_doctor -n "$@" < "$TMP/ops" 2>&1)
	code=$?
	ops=$(printf "%s" "$got" | sed -n 's/^Operations *//p')
	if [ "$ref" = "OK ${ops:-0}" ] && [ "$code" = 0 ]; then
		ok "$name ($ref)"
	elif [ "${ref%% *}" = KO ] && [ "$code" = 1 ]; then
		ok "$name (both KO)"
	else
		ko "$name (checker: $ref, ps_doctor: exit $code, $ops ops)"
	fi
}

# ---------------------------------------------------------------- build
part "Build and norme"
if make re > "$TMP/build" 2>&1 && ! grep -q 'warning' "$TMP/build"; then
	ok "make re without warning"
else
	ko "make re"; tail -5 "$TMP/build"
fi
t "no relink" 0 "Nothing to be done\|up to date" "make 2>&1"
NORM=$(command -v norminette || echo "${NORMINETTE:-}")
if [ -n "$NORM" ] && [ -x "$NORM" ]; then
	t "norminette" - "^0$" "$NORM src include | grep -cv ': OK!$'"
else
	sk "norminette" "not found, set NORMINETTE=/path"
fi
t "make test" - " 0 failed" "make test 2>&1 | tail -1"

# ------------------------------------------------------------ real sort
part "Your push_swap vs an independent checker ($PS)"
if [ ! -x "$PS" ]; then
	sk "real push_swap" "$PS not found"
else
	for n in 3 5 100 500; do
		same "$n random" $(rand $n)
		same "$n sorted" $(seq 1 $n)
		same "$n reversed" $(seq $n -1 1)
	done
	same "1 number" 42
	same "INT_MIN and INT_MAX" 2147483647 -2147483648 0
	same "one string \"3 2 1\"" "3 2 1"
	same "mixed \"3 2\" 1" "3 2" 1
	for i in $(seq 1 20); do
		same "random size, run $i" $(rand $(( (RANDOM % 600) + 1 )))
	done
fi

# ------------------------------------------------------------ inputs
part "Numbers given to ps_doctor (accepted = exit 0, refused = exit 2)"
t "INT_MAX"              0 "OK" "./ps_doctor -n 2147483647 < /dev/null"
t "INT_MIN and INT_MAX"  0 "OK" "./ps_doctor -n -2147483648 2147483647 < /dev/null"
t "+5"                   0 "OK" "./ps_doctor -n 3 +5 < /dev/null"
t "-0"                   0 "OK" "./ps_doctor -n -0 1 < /dev/null"
t "00012"                0 "OK" "./ps_doctor -n 5 00012 < /dev/null"
t "one string"           0 "OK" "./ps_doctor -n '1 2 3' < /dev/null"
t "duplicate"            2 "1 is there twice" "./ps_doctor -n 1 2 1 < /dev/null"
t "0 and -0"             2 "twice" "./ps_doctor -n 0 -0 < /dev/null"
t "INT_MAX+1"            2 "2147483648\" is not an int" "./ps_doctor -n 2147483648 < /dev/null"
t "INT_MIN-1"            2 "is not an int" "./ps_doctor -n -2147483649 < /dev/null"
t "1a"                   2 "\"1a\" is not an int" "./ps_doctor -n 1a < /dev/null"
t "sign alone"           2 "is not an int" "./ps_doctor -n 1 - 3 < /dev/null"
t "two signs"            2 "is not an int" "./ps_doctor -n --2 < /dev/null"
t "\" \""                2 "no numbers" "./ps_doctor -n ' ' < /dev/null"
t "\"\""                 2 "no numbers" "./ps_doctor -n '' < /dev/null"
t "no argument"          2 "Usage" "./ps_doctor < /dev/null"
t "--help"               0 "Usage" "./ps_doctor --help"
t "-n after the numbers" 0 "OK" "./ps_doctor 1 2 3 -n < /dev/null"

# ------------------------------------------------------------ broken
part "Broken push_swaps"
B=$TMP/bad; mkdir -p "$B"
mk() { printf "%s\n" "$2" > "$B/$1.c" && cc -w -o "$B/$1" "$B/$1.c"; }
mk segv    '#include <unistd.h>
int main(void){write(1,"pb\nra\n",6);*(volatile int*)0=1;}'
mk loop    'int main(void){for(;;);}'
mk spam    '#include <unistd.h>
int main(void){for(;;)write(1,"ra\nra\nra\nra\n",12);}'
mk garbage '#include <stdio.h>
int main(void){printf("sa\nDEBUG: a=[3 2 1]\nra\n");}'
mk crlf    '#include <stdio.h>
int main(void){printf("sa\r\n");}'
mk nul     '#include <unistd.h>
int main(void){write(1,"sa\n\0ra\n",7);}'
mk errout  '#include <stdio.h>
int main(void){printf("Error\n");return 1;}'
mk errerr  '#include <unistd.h>
int main(void){write(2,"Error\n",6);return 1;}'
mk silent  'int main(void){return 0;}'
mk leak    '#include <stdio.h>
#include <stdlib.h>
static void *volatile p;
int main(int c,char**v){(void)v;p=malloc(100);p=0;if(c>2)printf("sa\n");}'
export PS_DOCTOR_TIMEOUT=1
t "run: segfault"         1 "crashed (segmentation fault)" "./ps_doctor -n $B/segv 3 2 1"
t "run: endless loop"     1 "no end after 1 s"             "./ps_doctor -n $B/loop 3 2 1"
t "run: endless output"   1 "more than 64 MB"              "PS_DOCTOR_TIMEOUT=20 ./ps_doctor -n $B/spam 3 2 1"
t "run: debug line"       1 "line 2 is not"                "./ps_doctor -n $B/garbage 3 2 1"
t "run: windows new line" 1 'sa\\r'                        "./ps_doctor -n $B/crlf 2 1"
t "run: NUL byte"         1 '\\0ra'                        "./ps_doctor -n $B/nul 2 1"
t "run: Error on stdout"  1 "printed Error on a valid"     "./ps_doctor -n $B/errout 2 1"
t "pipe: Error on stdout" 1 "Error goes on stderr"         "$B/errout | ./ps_doctor -n 2 1"
t "run: Error on stderr"  1 "printed Error on a valid"     "./ps_doctor -n $B/errerr 2 1"
t "run: prints nothing"   1 "push_swap printed nothing"    "./ps_doctor -n $B/silent 2 1"
t "pipe: prints nothing"  1 "did push_swap crash or print" "$B/silent | ./ps_doctor -n 2 1"
t "pipe: segfault (crash hidden by the pipe)" 1 "still in B" "$B/segv | ./ps_doctor -n 3 2 1"
t "pipe: endless loop"    124 "Still waiting"     "timeout 3 sh -c '$B/loop | ./ps_doctor -n 3 2 1'"
t "pipe: endless output"  1 "more than 64 MB"     "$B/spam | ./ps_doctor -n 3 2 1"
t "pipe: NUL byte"        1 '\\0ra'               "$B/nul | ./ps_doctor -n 2 1"
t "batch: segfault"       1 "segmentation fault"  "./ps_doctor --batch $B/segv 3"
t "batch: endless loop"   1 "no end"              "./ps_doctor --batch $B/loop 3"
t "batch: endless output" 1 "64 MB"               "PS_DOCTOR_TIMEOUT=20 ./ps_doctor --batch $B/spam 3 1"
export PS_DOCTOR_TIMEOUT=10
if command -v valgrind > /dev/null; then
	t "eval: leak found"  1 "leak: definitely lost" "./ps_doctor --eval $B/leak"
else
	sk "eval: leak found" "no valgrind"
fi

# ------------------------------------------------------------ paths
part "Paths and rights"
printf 'int main(void){return 0;}\n' > "$TMP/noexec.c"; cc -o "$TMP/noexec" "$TMP/noexec.c"
chmod 644 "$TMP/noexec"
t "missing program"       2 "cannot run"  "./ps_doctor -n ./nothing_here/push_swap 3 2 1"
t "folder without push_swap (run)"   2 "no push_swap in" "./ps_doctor -n include 3 2 1"
t "folder without push_swap (batch)" 2 "no push_swap in" "./ps_doctor --batch include 5"
t "folder without push_swap (eval)"  2 "no push_swap in" "./ps_doctor --eval include"
t "not executable"        2 "cannot run"  "./ps_doctor -n $TMP/noexec 3 2 1"
mkdir "$TMP/ro"; chmod 555 "$TMP/ro"
if [ -x "$PS" ]; then
	t "read-only folder (batch)" 0 "Could not write" \
		"cd $TMP/ro && $PWD/ps_doctor --batch $(realpath "$PS") 5 2"
	rm -f ps_eval_fail.txt
fi

# ------------------------------------------------------------ colors
part "Colors"
t "no colors in a pipe" - "^0$" "./ps_doctor -n 1 2 < /dev/null | grep -c $'\033'"
pty() { python3 -c '
import os, pty, sys
pid, fd = pty.fork()
if pid == 0:
    os.dup2(os.open("/dev/null", os.O_RDONLY), 0)
    os.execv("./ps_doctor", ["ps_doctor", "-n", "1", "2"])
out = b""
while True:
    try:
        d = os.read(fd, 4096)
    except OSError:
        break
    if not d:
        break
    out += d
print(out.count(b"\x1b"))'; }
t "colors in a terminal" 0 "^[1-9]" "pty"
t "NO_COLOR in a terminal" 0 "^0$" "NO_COLOR=1 pty"

# ------------------------------------------------------------ perf
part "Speed (ps_doctor only, push_swap output saved first)"
speed() {
	name=$1; max=$2; shift 2
	s=$(python3 -c '
import subprocess, sys, time
t = time.time()
r = subprocess.run(sys.argv[2:], stdin=open(sys.argv[1]),
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
print("%.2f %d" % (time.time() - t, r.returncode))' "$TMP/big" ./ps_doctor -n "$@")
	if [ "${s#* }" -le 1 ] && python3 -c "import sys; sys.exit(not $max > ${s% *})"; then
		ok "$name: ${s% *} s (max $max s)"
	else
		ko "$name: ${s% *} s, exit ${s#* } (max $max s)"
	fi
}
if [ -x "$PS" ]; then
	for n in 1000 5000; do
		ARG=$(rand $n); "$PS" $ARG > "$TMP/big"
		speed "$n numbers, $(wc -l < "$TMP/big") ops" 3 $ARG
	done
fi
{ echo sa; yes 'ra
rra' | head -2000000; } > "$TMP/big"
speed "2 million operations" 3 2 1

# ------------------------------------------------------------ memory
part "Memory (valgrind on ps_doctor)"
if ! command -v valgrind > /dev/null; then
	sk "valgrind" "not installed"
else
	VG="valgrind -q --leak-check=full --show-leak-kinds=definite,indirect --errors-for-leak-kinds=definite,indirect --error-exitcode=42"
	ARG=$(seq 100 -1 1 | tr '\n' ' ')
	t "run mode, 100 numbers" 0 "Result" "$VG ./ps_doctor -n tests/push_swap $ARG; [ \$? != 42 ]"
	t "pipe mode, KO"         - "Result" "printf 'sa\n' | $VG ./ps_doctor -n 3 1 2; [ \$? != 42 ]"
	t "run mode, segfault"    0 "crashed" "$VG ./ps_doctor -n $B/segv 3 2 1; [ \$? != 42 ]"
	t "batch, 20 runs"        0 "Worst" "$VG ./ps_doctor --batch tests/push_swap 50 20; [ \$? != 42 ]"
	t "bad number"            0 "not an int" "$VG ./ps_doctor -n 1 2a < /dev/null; [ \$? != 42 ]"
	if [ "$FULL" = 1 ]; then
		t "make test under valgrind" - " 0 failed" "VALGRIND=1 make test 2>&1 | tail -1"
	else
		sk "make test under valgrind" "set FULL=1"
	fi
fi
rm -f ps_eval_fail.txt

printf "\n%d passed, %d failed, %d skipped\n" "$pass" "$fail" "$skip"
[ "$fail" = 0 ]
