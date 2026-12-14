#!/bin/sh
# Runs every test of push_swap_doctor. Needs ./ps_doctor (make).
# Set VALGRIND=1 to also check memory.

cd "$(dirname "$0")/.." || exit 1
pass=0
fail=0
VG=""
if [ "$VALGRIND" = 1 ]; then
	# debuginfod (Fedora) can hang valgrind on network lookups
	unset DEBUGINFOD_URLS
	VG="valgrind -q --leak-check=full --errors-for-leak-kinds=definite,indirect --error-exitcode=42"
fi

ok() { pass=$((pass + 1)); printf "  \033[32mOK\033[0m  %s\n" "$1"; }
ko() { fail=$((fail + 1)); printf "  \033[31mKO\033[0m  %s\n" "$1"; }

# expect NAME CODE PATTERN INPUT ARGS...
expect() {
	name=$1; code=$2; pattern=$3; input=$4; shift 4
	out=$(printf "%b" "$input" | $VG ./ps_doctor -n "$@" 2>&1)
	got=$?
	if [ "$got" = "$code" ] && printf "%s" "$out" | grep -q -- "$pattern"; then
		ok "$name"
	else
		ko "$name (exit $got, wanted $code)"
	fi
}

# batch NAME CODE PATTERN BUG ARGS...
batch() {
	name=$1; code=$2; pattern=$3; bug=$4; shift 4
	out=$(PS_BUG=$bug PS_DOCTOR_TIMEOUT=1 $VG ./ps_doctor --batch ./tests/push_swap "$@" 2>/dev/null)
	got=$?
	if [ "$got" = "$code" ] && printf "%s" "$out" | grep -q -- "$pattern"; then
		ok "$name"
	else
		ko "$name (exit $got, wanted $code)"
	fi
}

# run NAME CODE PATTERN BUG ARGS...: ps_doctor starts push_swap itself
run() {
	name=$1; code=$2; pattern=$3; bug=$4; shift 4
	out=$(PS_BUG=$bug PS_DOCTOR_TIMEOUT=1 $VG ./ps_doctor -n ./tests/push_swap "$@" 2>&1)
	got=$?
	if [ "$got" = "$code" ] && printf "%s" "$out" | grep -q -- "$pattern"; then
		ok "$name"
	else
		ko "$name (exit $got, wanted $code)"
	fi
}

# chunks NAME WANT PATTERN MODE SIZE SEED [OPTIONS]: chunk detection on the
# fake push_swap (PS_CHUNKS=MODE). WANT: has (PATTERN in the report),
# lacks (PATTERN not in it) or none (no chunks, window, Turk (either way),
# insertion, bubble, merge, selection, quicksort or radix MSD), and still
# sorted. Fixed seeds: never flaky.
chunks() {
	name=$1; want=$2; pattern=$3; mode=$4; size=$5; seed=$6; shift 6
	nums=$(awk -v n="$size" -v s="$seed" 'BEGIN { srand(s); for (i = 1; i <= n; i++) printf "%d ", int(rand() * 1000000) * 1000 + i }')
	out=$(PS_CHUNKS=$mode $VG ./ps_doctor -n ./tests/push_swap "$@" $nums 2>&1)
	if [ "$want" = has ] && printf "%s" "$out" | grep -q -- "$pattern"; then
		ok "$name"
	elif [ "$want" = none ] && printf "%s" "$out" | grep -q "OK, sorted" \
		&& ! printf "%s" "$out" | grep -q "Chunks      [0-9]\|Window\|^Turk\|^Selection\|^Quicksort\|^Insertion\|^Bubble\|^Merge\|^Radix MSD"; then
		ok "$name"
	elif [ "$want" = lacks ] && printf "%s" "$out" | grep -q "OK, sorted" \
		&& ! printf "%s" "$out" | grep -q -- "$pattern"; then
		ok "$name"
	else
		ko "$name"
	fi
}

# turkops NAME CODE PATTERN SEED AWK: the fake Turk on 100 numbers (seed),
# its moves changed by the awk program, then piped to ps_doctor.
turkops() {
	name=$1; code=$2; pattern=$3; seed=$4; prog=$5
	nums=$(awk -v n=100 -v s="$seed" 'BEGIN { srand(s); for (i = 1; i <= n; i++) printf "%d ", int(rand() * 1000000) * 1000 + i }')
	out=$(PS_ALGO=turk ./tests/push_swap $nums | awk "$prog" | $VG ./ps_doctor -n $nums 2>&1)
	got=$?
	if [ "$got" = "$code" ] && printf "%s" "$out" | grep -q -- "$pattern"; then
		ok "$name"
	else
		ko "$name (exit $got, wanted $code)"
	fi
}

# phases NAME WANT ENV SIZE SEED: "Phases" lines of the fake push_swap
# (ENV like PS_ALGO=turk). WANT: sum (shown, phases add up to the
# operations, no line over 80 columns) or none (no Phases line).
phases() {
	name=$1; want=$2; envs=$3; size=$4; seed=$5
	nums=$(awk -v n="$size" -v s="$seed" 'BEGIN { srand(s); for (i = 1; i <= n; i++) printf "%d ", int(rand() * 1000000) * 1000 + i }')
	out=$(env $envs $VG ./ps_doctor -n ./tests/push_swap $nums 2>&1)
	sum=$(printf "%s\n" "$out" | awk '/^Operations/ { o = $2 } /^Phases/ { p = 1 }
		/^Result/ { p = 0 } p && $0 ~ /%/ { sub(/%.*/, ""); s += $(NF - 1); n++ }
		p && length($0) > 80 { w = 1 } END { print (n >= 2 && s == o && !w) }')
	if [ "$want" = sum ] && [ "$sum" = 1 ]; then
		ok "$name"
	elif [ "$want" = none ] && printf "%s" "$out" | grep -q "^Result" \
		&& ! printf "%s" "$out" | grep -q "^Phases"; then
		ok "$name"
	else
		ko "$name"
	fi
}

# evalcheck NAME CODE PATTERN BUG [OPTIONS]: --eval on the fake push_swap
evalcheck() {
	name=$1; code=$2; pattern=$3; bug=$4; shift 4
	out=$(PS_BUG=$bug PS_DOCTOR_TIMEOUT=5 $VG ./ps_doctor --eval ./tests/push_swap "$@" 2>&1)
	got=$?
	if [ "$got" = "$code" ] && printf "%s" "$out" | grep -q -- "$pattern"; then
		ok "$name"
	else
		ko "$name (exit $got, wanted $code)"
	fi
}

cc -O2 -fwrapv -w -o tests/push_swap tests/fake_push_swap.c || exit 1
cc -Wall -Wextra -Werror -Iinclude tests/fuzz.c src/core/*.c src/parse/*.c \
	src/batch/config.c src/batch/args.c \
	src/analyze/*.c -o tests/fuzz || exit 1

echo "check mode"
expect "sorted with sa"            0 "sorted"          "sa\n"        2 1 3
expect "already sorted, no ops"    0 "sorted"          ""            1 2 3
expect "one number"                0 "sorted"          ""            42
expect "not sorted"                1 "out of order"    "ra\n"        2 1 3
expect "numbers left in B"         1 "still in B"      "pb\n"        1 2 3
expect "unknown operation"         1 "line 2"          "sa\nhello\n" 2 1 3
expect "trailing space"            1 '"sa "'           "sa \n"       2 1 3
expect "two ops on one line"       1 "line 1"          "sa sb\n"     2 1 3
expect "KO in a pipe: crash hint"  1 "A pipe hides it" "pb\n"        2 1
expect "empty line"                1 "line 2"          "sa\n\n"      2 1 3
expect "windows new line"          1 'sa\\r'          "sa\r\n"      2 1 3
expect "no new line at the end"    0 "sorted"          "sa"          2 1 3
expect "duplicate numbers"         2 "Error"           ""            1 1
expect "not a number"              2 "Error"           ""            1 x
expect "int overflow"              2 "Error"           ""            2147483648
expect "int min is fine"           0 "sorted"          ""            -2147483648 0
expect "pb pa wasted"              0 "pb then pa"      "pb\npa\nsa\n" 2 1 3
expect "pb pb pa pa: one spot"     0 "2 times in a row" "pb\npb\npa\npa\nsa\n" 2 1 3
expect "pb pa pb pa: one spot"     0 "2 times in a row" "pb\npa\npb\npa\nsa\n" 2 1 3
expect "ra rra wasted"             0 "#1 "          "ra\nrra\nsa\n" 2 1 3
expect "NUL byte in the output"    1 'line 2.*\\0'    "sa\n\\0ra\n"  2 1 3
expect "terminal codes shown, not run" 1 'line 2.*\\x1B\[2J' "sa\n\\033[2J\n" 2 1 3
expect "non-ASCII byte as \\xNN"  1 '"\\xE9"'        "sa\n\\0351\n" 2 1 3
expect "Error on stdout"           1 "goes on stderr"  "Error\n"     2 1 3
expect "bad number is named"       2 '"1a"'            ""            1a 2
expect "duplicate is named"        2 "1 is there"      ""            1 2 1
expect "no numbers"                2 "no numbers"      ""            ""
expect "-n after the numbers"      0 "sorted"          "sa\n"        2 1 3 -n
expect "moves of each kind"        0 "Moves *sa 1"     "sa\n"        2 1 3
expect "target for 3 numbers"      0 "Target"          "ra\nrra\nsa\nsa\nsa\n" 2 1 3

echo "run mode (ps_doctor starts push_swap)"
run "sorted"                       0 "OK, sorted"      ""       3 1 2
run "crash"                        1 "segmentation"    crash    3 1 2
run "endless loop"                 1 "no end after 1"  hang     3 1 2
run "Error on a valid input"       1 "printed Error"   error    3 1 2
run "endless output"               1 "more than 64 MB" spam     3 1 2
run "sorted, exit code 1: OK"      0 "OK, sorted"      exit1    3 1 2
run "sorted, exit code 1: warned"  0 "Exit code   1: on a valid input" exit1 3 1 2
run "not sorted, exit code 1: KO"  1 "still in B"      ko+exit1 3 1 2
run "advice on a slow algorithm"   0 "algorithm itself" ""     $(awk 'BEGIN { srand(7); for (i = 1; i <= 100; i++) printf "%d ", int(rand() * 1000000) * 100 + i }')
out=$(./ps_doctor -n ../ 1 2 2>&1); [ $? = 2 ] && printf "%s" "$out" | grep -q "no push_swap in" && ok "folder instead of push_swap" || ko "folder instead of push_swap"

echo "batch mode"
batch "good program, 3 numbers"   0 "120 runs\|6 runs" ""      3
batch "good program, 5 numbers"   0 "every order"    ""      5
batch "random runs"               0 "Average"        ""      20 5
batch "program prints Error"      1 "printed Error"  error   3
batch "program crashes"           1 "crashed"        crash   3
batch "program leaves B"          1 "still in B"     ko      3
batch "program hangs"             1 "no end after 1" hang    3
batch "closes output then hangs"  1 "no end after 1" close   3
batch "overflow on big numbers"   1 "out of order"   overflow 100 5
batch "trailing space in output"  1 "line 1"         space   3
batch "debug text on stderr"      0 "Failed *.*0"    stderr  3
batch "reads stdin"               0 "Failed *.*0"    stdin   3
batch "endless output"            1 "more than 64"   spam    3
batch "sorted, exit code 1: OK"    0 "Failed *.*0"    exit1   3
batch "sorted, exit code 1: warned" 0 "6 run(s) sorted but ended with code 1" exit1 3
batch "not sorted, exit code 1"   1 "exited with code 1" ko+exit1 3
out=$(./ps_doctor --batch ./nope 3 2>&1); [ $? = 2 ] && ok "missing program" || ko "missing program"
out=$(./ps_doctor -n ../no_such_project 3 2 1 2>&1)
[ $? = 2 ] && printf "%s" "$out" | grep -q "does not exist" && ok "missing folder: said so" || ko "missing folder: said so"
out=$(./ps_doctor --batch ./include 3 2>&1); [ $? = 2 ] && printf "%s" "$out" | grep -q "no push_swap in" && ok "folder instead of push_swap" || ko "folder instead of push_swap"

echo "eval mode"
evalcheck "good program"                0 "All good"             ""
evalcheck "no error check"              1 "should print Error"   noerr
evalcheck "Error on stdout"             1 "on stdout"            errout
evalcheck "Error without new line"      1 "new line"             nonl
evalcheck "output on sorted input"      1 "should print nothing" sortedout
evalcheck "crash"                       1 "segmentation"         crash
evalcheck "failed numbers saved"        1 "ps_eval_fail.txt"     crash100
evalcheck "eval: exit code 1 still KO"  1 "exit code is not 0"   exit1
rm -f ps_eval_fail.txt
if command -v valgrind >/dev/null; then
	evalcheck "leak"                    1 "definitely lost"      leak
else
	echo "  (valgrind not found: leak test skipped)"
fi
for args in "0" "abc" "100x" "1001" "100 0" "100 5 7"; do
	./ps_doctor --batch ./tests/push_swap $args >/dev/null 2>&1
	[ $? = 2 ] && ok "bad arguments: $args" || ko "bad arguments: $args"
done
rm -f ps_worst.txt

echo "push_swap options (new subject) and project folder"
out=$($VG ./ps_doctor -n ./tests 3 1 2 2>&1); [ $? = 0 ] && printf "%s" "$out" | grep -q "OK, sorted" && ok "project folder instead of push_swap" || ko "project folder instead of push_swap"
out=$($VG ./ps_doctor -n ./tests/ 3 1 2 2>&1); [ $? = 0 ] && printf "%s" "$out" | grep -q "OK, sorted" && ok "project folder with a /" || ko "project folder with a /"
run "option goes to push_swap"     0 "Strategy    complex"   flags --complex 3 1 2
run "option after the numbers"     0 "Strategy    simple"    flags 3 1 2 --simple
run "strategy read with --bench"   0 "Adaptive / O(n^2)"     flags 3 1 2
run "disorder shown"               0 "disorder 42.00%"       flags 3 1 2
run "old push_swap refuses option" 1 "new subject only"      ""    --complex 3 1 2
out=$($VG ./ps_doctor -n ./tests/push_swap 3 1 2 2>&1); [ $? = 0 ] && ! printf "%s" "$out" | grep -q "Strategy" && ok "old push_swap: no strategy line" || ko "old push_swap: no strategy line"
expect "option in a pipe"           0 "--complex (asked)"     "sa\n" --complex 2 1
batch "option in batch"             0 "--simple (asked)"      flags --simple 3
batch "worst run keeps the option"  0 'push_swap --simple $(cat' flags --simple 3
evalcheck "option in eval"          0 "All good"              flags --complex
evalcheck "eval: --bench may use stderr" 0 "All good"         flags --bench
evalcheck "eval: option unknown"    1 "printed Error"         ""    --complex
rm -f ps_worst.txt ps_eval_fail.txt

echo "chunks (seen from the moves only)"
chunks "3 chunks, 100 numbers"        has  "Chunks      3 of about 33 numbers"  3      100 1
chunks "5 chunks, 100 numbers"        has  "Chunks      5 of about 20 numbers"  5      100 2
chunks "8 chunks, 100 numbers"        has  "Chunks      8 of about 12 numbers"  8      100 3
chunks "11 chunks, 100 numbers"       has  "Chunks      11 "                   11     100 4
chunks "11 chunks, 500 numbers"       has  "Chunks      11 of about 45 numbers" 11     500 5
chunks "5 chunks, rb for half"        has  "Chunks      5 of about 100 numbers" 5:half 500 6
chunks "uneven chunks, 100 numbers"   has  "Chunks      5: 10 25 15 35 15 numbers"   irr 100 7
chunks "uneven chunks, 500 numbers"   has  "Chunks      5: 50 125 75 175 75 numbers" irr 500 8
chunks "sliding window: no chunks"    lacks "Chunks      [0-9]" window 100 9
chunks "sliding window, 100 numbers"  has  "Window      sliding, 15 wide" window 100 9
chunks "sliding window, 500 numbers"  has  "Window      sliding, 33 wide" window 500 10
chunks "window: width not sure"       has  "Window      sliding, 14 to 15 wide" window 100 8
chunks "window: in-window number turned away" none "" window:skip 100 10
chunks "window, 500: number turned away" none "" window:skip 500 10
PS_CHUNKS=window run "window: none turned away"  0 "sliding, at least 3 wide" "" $(awk 'BEGIN { for (b = 0; b < 25; b++) for (k = 0; k < 4; k++) printf "%d ", b * 4 + 3 - k }')
chunks "chunks are not a window"      lacks "Window"  5     500 2
chunks "random push order: nothing"   none ""        1      100 15
chunks "selection sort: no chunks"    lacks "Chunks      [0-9]" ""  100 11
chunks "selection, always ra"         has  "Selection   each pb pushed the smallest of A: " "" 100 11
PS_ALGO=sel chunks "selection, shortest way"  has "the shortest way each time" "" 100 24
PS_ALGO=turk chunks "Turk is not selection" lacks "^Selection" "" 100 21
chunks "too few numbers: no guess"    none ""  5      40  12
chunks "--chunks 4 forced"            has  "Chunks      4 of about 25 numbers (from --chunks)" "" 100 13 --chunks 4
PS_BUG=flags chunks "medium but none: said"  has "Chunks      not detected: the pushes to B show no clear rank ranges,$" 1 100 14 --medium
PS_BUG=flags chunks "medium, no ranges: mistake?" has "^            a mistake only if you meant a chunk sort$" 1 100 14 --medium
PS_BUG=flags PS_ALGO=radix chunks "medium, half pushed: why" has "not detected: only 50 / 100 numbers went to B before the first pa,$" "" 100 14 --medium
PS_BUG=flags PS_ALGO=radix chunks "medium, half pushed: mistake?" has "^            chunks push almost all first: a mistake only if you meant chunks$" "" 100 14 --medium
PS_BUG=flags chunks "medium, 40 numbers: why"    has "not detected: only 40 numbers pushed, chunks are looked for from 60,$" 1 40 14 --medium
PS_BUG=flags chunks "medium, 40 numbers: no mistake" has "^            this is not a mistake$" 1 40 14 --medium
chunks "not asked: no not-detected line" lacks "not detected" 1 100 14
PS_ALGO=turk chunks "Turk: each push the cheapest" has "each of the 95 pushes was the cheapest" "" 100 21
PS_ALGO=turk chunks "Turk, 500 numbers"          has "each of the 495 pushes was the cheapest" "" 500 22
PS_ALGO=turk:add chunks "Turk: not the cheapest"   has "Turk        B kept in order: .*pushes were not the cheapest" "" 100 23
PS_ALGO=turk:add chunks "Turk: cost at each choice" has "^            +[0-9]* moves at the time of each choice (the total can differ)$" "" 100 23
PS_ALGO=insert chunks "insertion, 100 numbers"   has "^Insertion   O(n^2): each pb took the top of A" "" 100 23
PS_ALGO=insert chunks "insertion, shortest turn" has "B turned the shortest way each time" "" 500 24
PS_ALGO=insert:bad chunks "insertion: long way"  has "took more moves than the shortest turn of B.*, +[0-9]* moves" "" 100 23
PS_ALGO=turk:top chunks "top of A each time: insertion" lacks "^Turk " "" 100 23
PS_ALGO=turk:add chunks "Turk is not insertion"  lacks "^Insertion" "" 100 23
PS_ALGO=insert chunks "insertion, 5 numbers: no guess" none "" "" 5 25
PS_ALGO=bubble chunks "bubble, 100 numbers"      has "^Bubble      O(n^2): [0-9]* passes of sa and ra over A" "" 100 27
PS_ALGO=bubble chunks "bubble, 500 numbers"      has "^Bubble      O(n^2): " "" 500 28
PS_ALGO=bubble:bad chunks "bubble: turns for nothing" has "full turn(s) of A without a swap.*, +[0-9]* moves" "" 100 27
PS_ALGO=bubble chunks "bubble is nothing else"   lacks "^Insertion\|^Selection\|^Turk\|^Quicksort\|^Chunks      [0-9]\|^Window" "" 100 27
PS_ALGO=bubble chunks "bubble, 5 numbers: no guess" none "" "" 5 29
PS_ALGO=bucket chunks "bucket sort: seen as chunks" has "^Chunks      15 of about" "" 100 30
PS_ALGO=bucket chunks "chunks: other names, class" has "O(n sqrt n): a chunk sort, also called block, bucket or range sort" "" 500 31
PS_ALGO=bucket:bad chunks "bucket sort, 2 buckets"   has "^Chunks      2 of about 250" "" 500 31
PS_ALGO=merge chunks "merge sort, 100 numbers"   has "^Merge       O(n log n): 99 merges of 2 sorted runs" "" 100 32
PS_ALGO=merge chunks "merge sort, 500 numbers"   has "no block came back on top the long way" "" 500 33
PS_ALGO=merge:bad chunks "merge: back the long way" has "block(s) came back on top the long way.*, +[0-9]* moves" "" 100 32
PS_ALGO=merge:bad chunks "merge with ra/rb: no radix" lacks "looks like radix" "" 100 32
PS_ALGO=merge chunks "merge sort, 5 numbers: no guess" none "" "" 5 34
PS_ALGO=msd chunks "radix MSD, 100 numbers"   has "^Radix MSD   O(n log n): [0-9]* splits on the bits of the ranks" "" 100 35
PS_ALGO=msd chunks "radix MSD: uneven first split" has "the first split is rank < 256: .*256 and 244 numbers" "" 500 36
PS_ALGO=msd chunks "radix MSD is not quicksort" lacks "^Quicksort" "" 100 35
PS_ALGO=quick chunks "quicksort is not radix MSD" lacks "^Radix MSD" "" 100 35
PS_ALGO=msd chunks "128 numbers: MSD = median" lacks "^Radix MSD" "" 128 37
PS_ALGO=msd chunks "radix MSD, 5 numbers: no guess" none "" "" 5 38
PS_ALGO=msd chunks "20 numbers: median or MSD?" has "too few splits to tell a median pivot from the bits" "" 20 39
chunks "chunks are not Turk"          lacks "Turk        B"  5      500 2
chunks "chunks are not selection"     lacks "^Selection"  5      500 2
PS_ALGO=quick chunks "quicksort, 100 numbers"   has "Quicksort   " "" 100 25
PS_ALGO=quick chunks "quicksort, 500 numbers"   has "Quicksort   " "" 500 26
PS_ALGO=quick chunks "quicksort is not chunks"  lacks "Chunks      [0-9]" "" 100 25
PS_ALGO=quick chunks "--chunks over quicksort"  has "(from --chunks)" "" 100 25 --chunks 4
chunks "chunks are not quicksort"     lacks "^Quicksort"  5      500 2
PS_ALGO=turk chunks "Turk is not quicksort" lacks "^Quicksort" "" 100 21
chunks "a window is not Turk"         lacks "Turk        B"  window 500 10
PS_ALGO=turk chunks "Turk one way: return not judged" has "^Turk return not detected: your return always takes the top of B:$" "" 100 21
PS_ALGO=turk chunks "return top of B: no mistake" has "^            nothing to judge, this is not a mistake$" "" 100 21
turkops "return with sa: why"      0 "^Turk return not detected: your return also uses sa, sb, ss or pb,$" 21 '{ print } /^pa/ && ++n == 2 { print "sa"; print "sa" }'
turkops "return with sa: no mistake" 0 "^            only pa and rotations can be priced: this is not a mistake$" 21 '{ print } /^pa/ && ++n == 2 { print "sa"; print "sa" }'
turkops "return out of order: why" 1 "^Turk return not detected: .*a pa put a number out of order in A" 21 '/^pa/ { n++ } n == 1 && !/^pa/ && !d { d = 1; next } { print }'
turkops "return out of order: the KO" 1 "^            pa and rotations cannot fix it: this is the mistake behind the KO$" 21 '/^pa/ { n++ } n == 1 && !/^pa/ && !d { d = 1; next } { print }'
turkops "return biggest down: why" 0 "^Turk return not detected: your return takes B from the biggest down:$" 10 '{ print } /^pa/ && ++n == 2 { print "rb"; print "rrb" }'
turkops "return biggest down: no mistake" 0 "^            the order is fixed, nothing to judge, this is not a mistake$" 10 '{ print } /^pa/ && ++n == 2 { print "rb"; print "rrb" }'
turkops "Turk return judged: no reason" 0 "^Turk return A kept in order" 21 '{ print } /^pa/ && ++n == 2 { print "rb"; print "rrb" }'

echo "benchmarks (numbers only, at 100 and 500)"
B100="Benchmarks  on 100 numbers (30 runs of the test sorts, see README):$"
chunks "chunks, 100: header"        has "^$B100" 5 100 3
chunks "chunks, 100: benchmarks"    has "^            5-8 chunks 745-765, sliding window ~580, Turk 555-570$" 5 100 3
chunks "chunks, 500: benchmarks"    has "^            10-16 chunks 7265-7460, sliding window ~5045, Turk 4550-5100$" 8 500 4
chunks "window: benchmarks"         has "^            sliding window ~580, Turk 555-570$" window 100 3
PS_ALGO=turk chunks "Turk: benchmarks"   has "^            sliding window ~580, Turk 555-570$" "" 100 3
PS_ALGO=turk:both chunks "Turk back, 500: benchmarks" has "^            sliding window ~5045, Turk 4550-5100$" "" 500 5
PS_ALGO=insert chunks "insertion: benchmarks"   has "^            insertion ~1450, 5-8 chunks 745-765, Turk 555-570$" "" 100 3
PS_ALGO=sel chunks "selection, 500: benchmarks" has "^            selection ~32025, 10-16 chunks 7265-7460, Turk 4550-5100$" "" 500 3
PS_ALGO=bubble chunks "bubble: benchmarks"      has "^            bubble ~11045, 5-8 chunks 745-765, Turk 555-570$" "" 100 3
PS_ALGO=quick chunks "quicksort: benchmarks"    has "^            quicksort ~720, 2 pivots ~735, Turk 555-570$" "" 100 3
PS_ALGO=quick2 chunks "2 pivots, 500: benchmarks" has "^            quicksort ~5245, 2 pivots ~4890, Turk 4550-5100$" "" 500 3
PS_ALGO=merge chunks "merge sort: benchmarks"   has "^            merge sort ~1675, quicksort ~720, Turk 555-570$" "" 100 3
PS_ALGO=msd chunks "radix MSD: benchmarks"      has "^            radix MSD ~755, quicksort ~720, Turk 555-570$" "" 100 3
PS_ALGO=turk chunks "99 numbers: no benchmarks" lacks "^Benchmarks" "" 99 3
PS_ALGO=turk chunks "501 numbers: no benchmarks" lacks "^Benchmarks" "" 501 3
PS_ALGO=radix chunks "radix: no benchmarks (advice)" lacks "^Benchmarks" "" 100 3
chunks "nothing found: no benchmarks" lacks "^Benchmarks" 1 100 15

echo "where the moves go (phases)"
phases "chunks: phases add up"     sum PS_CHUNKS=5      100 3
phases "chunks, 500: phases"       sum PS_CHUNKS=8      500 4
phases "window: phases"            sum PS_CHUNKS=window 100 3
phases "Turk: phases"              sum PS_ALGO=turk     100 3
phases "Turk both ways: phases"    sum PS_ALGO=turk:both 500 5
phases "insertion: phases"         sum PS_ALGO=insert   100 3
phases "selection: phases"         sum PS_ALGO=sel      100 3
phases "quicksort: no phases"      none PS_ALGO=quick   100 3
phases "radix: no phases"          none PS_ALGO=radix   100 3
phases "merge sort: no phases"     none PS_ALGO=merge   100 3
phases "bubble: no phases"         none PS_ALGO=bubble  100 3
phases "radix MSD: no phases"      none PS_ALGO=msd     100 3
phases "5 numbers: no phases"      none PS_ALGO=turk    5   3
PS_CHUNKS=5 chunks "chunks: return is B turns" has "^            return to A         433  60% = 100 pa + 333 rotations of B$" 5 100 3
PS_ALGO=turk chunks "Turk: final turn of A"  has "^            final turn of A       3   1% = 3 rotations of A$" "" 100 3
turkops "moves after the last pa"  0 "^            after the last pa     9   2% = 7 rotations of A + 2 swaps$" 21 '{ print } END { print "sa"; print "sa" }'
PS_ALGO=turk chunks "one move: singular"   has "+ 1 swap$" "" 100 1
nums=$(awk -v n=100 -v s=21 'BEGIN { srand(s); for (i = 1; i <= n; i++) printf "%d ", int(rand() * 1000000) * 1000 + i }')
out=$(PS_ALGO=turk ./tests/push_swap $nums | awk '/^pa/ { n++ } n == 1 && !/^pa/ && !d { d = 1; next } { print }' | $VG ./ps_doctor -n $nums 2>&1)
printf "%s" "$out" | grep -q "^Result      .*KO" && ! printf "%s" "$out" | grep -q "^Phases" \
	&& ok "KO: no phases" || ko "KO: no phases"
PS_ALGO=turk:both chunks "Turk return: the cheapest" has "each of the 96 returns was the cheapest" "" 100 27
PS_ALGO=turk:both chunks "Turk return, 500 numbers"  has "each of the 496 returns was the cheapest" "" 500 28
PS_ALGO=turk:bad chunks "Turk return: not the cheapest" has "Turk return A kept in order: .*returns were not the cheapest" "" 100 29
PS_ALGO=turk:bad chunks "Turk return: cost at each choice" has "^            +[0-9]* moves at the time of each choice (the total can differ)$" "" 100 29
chunks "chunks back are not Turk"     lacks "^Turk return"  5      500 2
PS_ALGO=sel chunks "selection back is not Turk" lacks "^Turk return" "" 100 24
PS_ALGO=quick chunks "quicksort back is not Turk" lacks "^Turk return" "" 500 26
chunks "window back is not Turk"      lacks "^Turk return"  window 500 10
PS_ALGO=quick2 chunks "2 pivots, 100 numbers"   has "Quicksort   2 pivots: 13 splits into 3 zones (7 of A, 6 of B), recursion depth 3" "" 100 30
PS_ALGO=quick2 chunks "2 pivots: the first pivots" has "first split: rank < 33 | < 66 | the rest" "" 100 30
PS_ALGO=quick2 chunks "2 pivots, 500 numbers"   has "recursion depth 5" "" 500 30
PS_ALGO=quick2 chunks "2 pivots are not chunks" lacks "Chunks      [0-9]" "" 100 30
PS_ALGO=quick chunks "1 pivot is not 2 pivots"  lacks "^Quicksort   2 pivots" "" 100 25
chunks "chunks with rb are not 2 pivots" lacks "^Quicksort"  5:half 500 2
PS_ALGO=radix chunks "radix is radix"          has "looks like radix sort" "" 100 31
PS_ALGO=radix chunks "radix is not quicksort"  lacks "^Quicksort" "" 500 31
PS_ALGO=radix chunks "radix: only pb, pa and ra" has "only pb, pa and ra: this looks like radix" "" 100 31
PS_ALGO=radix:b chunks "radix with rb: says rb"   has "only pb, pa, ra and rb: this looks like radix" "" 100 31
PS_ALGO=radix:b chunks "radix with rb: no fixed count" lacks "1084 for 100" "" 100 31
PS_ALGO=turk:both chunks "Turk is not 2 pivots" lacks "^Quicksort" "" 500 28
out=$(./ps_doctor -n ./tests/push_swap --chunks 0 3 2 1 2>&1); [ $? = 2 ] && ok "--chunks 0 refused" || ko "--chunks 0 refused"

echo "grades (new subject 1.0.0, and the old 5/5 scale)"
# n sorted numbers + k times "sa": still sorted, exactly k operations
S100=$(seq 1 100); S500=$(seq 1 500)
# lacks NAME PATTERN INPUT ARGS...: exit 0 and PATTERN not in the report
lacks() {
	name=$1; pattern=$2; input=$3; shift 3
	out=$(printf "%b" "$input" | $VG ./ps_doctor -n "$@" 2>&1)
	got=$?
	if [ "$got" = 0 ] && ! printf "%s" "$out" | grep -q -- "$pattern"; then
		ok "$name"
	else
		ko "$name (exit $got)"
	fi
}
sas() { printf 'sa\\n%.0s' $(seq 1 "$1"); }
expect "100: 698 is excellent"          0 "Grade       excellent" "$(sas 698)" $S100
expect "100: 700 is good"               0 "Grade       good"      "$(sas 700)" $S100
expect "100: 1498 is good"              0 "Grade       good"      "$(sas 1498)" $S100
expect "100: 1500 is pass"              0 "Grade       pass"      "$(sas 1500)" $S100
expect "100: 2000 is fail"              0 "Grade       fail"      "$(sas 2000)" $S100
expect "500: 5498 is excellent"         0 "Grade       excellent" "$(sas 5498)" $S500
expect "500: 5500 is good"              0 "Grade       good"      "$(sas 5500)" $S500
expect "500: 8000 is pass"              0 "Grade       pass"      "$(sas 8000)" $S500
expect "500: 12000 is fail"             0 "Grade       fail"      "$(sas 12000)" $S500
expect "the scale is named"             0 "(new subject"          "$(sas 2)" $S100
expect "target: next grade, then top"   0 "under 1500 operations for good (1 to cut), 700 for excellent" "$(sas 1500)" $S100
expect "target from good: excellent"    0 "under 700 operations for excellent (1 to cut)$" "$(sas 700)" $S100
lacks  "excellent: no target"           "^Target" "$(sas 2)" $S100
expect "--old-scale: 698 is 5/5"        0 "Grade       5/5"       "$(sas 698)" --old-scale $S100
expect "--old-scale: 900 is 3/5"        0 "Grade       3/5"       "$(sas 900)" --old-scale $S100
expect "--old-scale: 1500 is 0/5"       0 "Grade       0/5"       "$(sas 1500)" --old-scale $S100
expect "--old-scale: 5500 is 4/5"       0 "Grade       4/5"       "$(sas 5500)" --old-scale $S500
expect "--old-scale: target 5/5"        0 "under 700 operations for 5/5" "$(sas 1500)" --old-scale $S100
expect "3 numbers: OK, no scale"        0 "Grade       OK$"       "rra\n" 2 3 1
expect "5 numbers: KO over 12"          0 "Grade       KO$"       "$(sas 14)" 1 2 3 4 5
N100=$(awk 'BEGIN { srand(7); for (i = 1; i <= 100; i++) printf "%d ", int(rand() * 1000000) * 1000 + i }')
run   "old push_swap (refuses --bench): old scale" 0 "Grade       [0-5]/5   (old subject" "" $N100
run   "old push_swap, Error on stdout: old scale" 0 "(old subject" errout $N100
run   "new push_swap (knows --bench): new scale"   0 "Grade       [a-z]*   (new subject" flags $N100
run   "new push_swap, --bench given: new scale"    0 "(new subject" flags --bench $N100
run   "new push_swap, --old-scale: old scale"      0 "(old subject" flags --old-scale $N100
batch "batch, old push_swap: old scale"   0 "Grades (old subject" "" 100 3
batch "batch, Error on stdout: old scale"  0 "Grades (old subject" errout 100 3
batch "batch, new push_swap: new scale"   0 "Grades (new subject" flags 100 3
batch "batch worst run, new scale"        0 "grade fail"          flags 100 3
batch "batch --old-scale"                 0 "Grades (old subject" flags --old-scale 100 3
echo ""
echo "analyzer fuzz (rewrite must end in the same state and never be longer)"
res=$(awk -v SEED=42 -v COUNT=3000 -f tests/gen_cases.awk | ./tests/fuzz \
	| awk '{ t++; if ($3 != 1) d++; if ($5 != 1) l++ } END { print t, d+0, l+0 }')
set -- $res
[ "$1" = 3000 ] && [ "$2" = 0 ] && [ "$3" = 0 ] \
	&& ok "$1 random cases, $2 different, $3 longer" \
	|| ko "$1 random cases, $2 different, $3 longer"

echo ""
echo "$pass passed, $fail failed"
[ "$fail" = 0 ]
