#!/bin/sh
# Runs every test of push_swap_doctor. Needs ./ps_doctor (make).
# Set VALGRIND=1 to also check memory.

cd "$(dirname "$0")/.." || exit 1
pass=0
fail=0
VG=""
if [ "$VALGRIND" = 1 ]; then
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

cc -O2 -fwrapv -w -o tests/push_swap tests/fake_push_swap.c || exit 1
cc -Wall -Wextra -Werror -Iinclude tests/fuzz.c src/core/*.c src/parse/*.c \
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
expect "empty line"                1 "line 2"          "sa\n\n"      2 1 3
expect "windows new line"          1 'sa\\r'          "sa\r\n"      2 1 3
expect "no new line at the end"    0 "sorted"          "sa"          2 1 3
expect "duplicate numbers"         2 "Error"           ""            1 1
expect "not a number"              2 "Error"           ""            1 x
expect "int overflow"              2 "Error"           ""            2147483648
expect "int min is fine"           0 "sorted"          ""            -2147483648 0
expect "pb pa wasted"              0 "pb then pa"      "pb\npa\nsa\n" 2 1 3
expect "ra rra wasted"             0 "#1 "          "ra\nrra\nsa\n" 2 1 3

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
out=$(./ps_doctor --batch ./nope 3 2>&1); [ $? = 2 ] && ok "missing program" || ko "missing program"
for args in "0" "abc" "100x" "1001" "100 0" "100 5 7"; do
	./ps_doctor --batch ./tests/push_swap $args >/dev/null 2>&1
	[ $? = 2 ] && ok "bad arguments: $args" || ko "bad arguments: $args"
done
rm -f ps_worst.txt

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
