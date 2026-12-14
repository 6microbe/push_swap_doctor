#!/bin/sh
# Measures the benchmarks of the report ("Benchmarks" line) on the fake
# push_swap: 30 runs per sort, same inputs (seeds 1001 to 1030), at 100 and
# 500 numbers. Each one is the mean, rounded to 5. Chunks: the chunk counts
# (3 to 20) whose mean is within 3% of the best one, and their means.
# Prints them in the order of the table of src/report/bench.c; with --check,
# compares them with it (exit 1 when they differ).

cd "$(dirname "$0")/.." || exit 1
[ -x tests/push_swap ] || cc -O2 -o tests/push_swap tests/fake_push_swap.c || exit 1

# mean SIZE ENV: mean count of moves over the 30 runs
mean() {
	for s in $(seq 1001 1030); do
		nums=$(awk -v n="$1" -v s="$s" 'BEGIN { srand(s); for (i = 1; i <= n; i++) printf "%d ", int(rand() * 1000000) * 1000 + i }')
		env "$2" ./tests/push_swap $nums | wc -l
	done | awk '{ t += $1 } END { printf "%.1f\n", t / NR }'
}

round5() { awk -v m="$1" 'BEGIN { printf "%d", int((m + 2.5) / 5) * 5 }'; }

# row SIZE: "{745, 765, 580, ...} 5 8"
row() {
	for k in $(seq 3 20); do
		echo "$k $(mean "$1" PS_CHUNKS=$k)"
	done > "${TMPDIR:-/tmp}/bench_chunks.$$"
	set -- "$1" $(awk '{ m[$1] = $2; if (b == "" || $2 < b) b = $2 }
		END { for (k = 3; k <= 20; k++) if (m[k] <= b * 1.03) { if (!lo) lo = k; hi = k }
		for (k = lo; k <= hi; k++) { if (!lm || m[k] < lm) lm = m[k]; if (m[k] > hm) hm = m[k] }
		print lo, hi, lm, hm }' "${TMPDIR:-/tmp}/bench_chunks.$$")
	rm -f "${TMPDIR:-/tmp}/bench_chunks.$$"
	out="{$(round5 "$4"), $(round5 "$5")"
	for e in PS_CHUNKS=window PS_ALGO=turk PS_ALGO=turk:both PS_ALGO=insert \
		PS_ALGO=sel PS_ALGO=bubble PS_ALGO=quick PS_ALGO=quick2 \
		PS_ALGO=merge PS_ALGO=msd; do
		out="$out, $(round5 "$(mean "$1" "$e")")"
	done
	echo "$out} $2 $3"
}

# flat SIZE: the numbers in the order of the table of bench.c
flat() { row "$1" | awk '{ gsub(/[{},]/, ""); print $(NF - 1), $NF, $0 }' | awk '{ NF -= 2; print }'; }

m100=$(flat 100)
m500=$(flat 500)
echo "measured, 100: $m100"
echo "measured, 500: $m500"
[ "$1" = --check ] || exit 0
code=$(sed -n '/t\[2\]\[14\] = /,/};/p' src/report/bench.c | sed 's/.*= //' \
	| tr -c '0-9\n' ' ' | tr -s ' \n' ' ' | sed 's/^ //; s/ $//')
echo "in bench.c:    $code"
[ "$code" = "$m100 $m500" ] && echo "same" && exit 0
echo "different: update src/report/bench.c and the README"
exit 1
