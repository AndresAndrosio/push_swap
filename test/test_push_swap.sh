#!/bin/sh
# End-to-end test: runs ../push_swap, replays its operations and checks that
# stack A ends sorted and stack B empty.

BIN=${BIN:-../push_swap}
fails=0

fail()
{
	printf 'KO %s\n' "$1"
	fails=$((fails + 1))
}

# $1: numbers, stdin: operations. Succeeds if the operations sort the numbers.
replay()
{
	awk -v input="$1" '
	function push(from, to,    i) {
		if (n[from] == 0) return
		for (i = n[to]; i > 0; i--) s[to, i] = s[to, i - 1]
		s[to, 0] = s[from, 0]; n[to]++
		for (i = 1; i < n[from]; i++) s[from, i - 1] = s[from, i]
		n[from]--
	}
	function swap(x,    t) {
		if (n[x] < 2) return
		t = s[x, 0]; s[x, 0] = s[x, 1]; s[x, 1] = t
	}
	function rot(x,    i, t) {
		if (n[x] < 2) return
		t = s[x, 0]
		for (i = 1; i < n[x]; i++) s[x, i - 1] = s[x, i]
		s[x, n[x] - 1] = t
	}
	function rrot(x,    i, t) {
		if (n[x] < 2) return
		t = s[x, n[x] - 1]
		for (i = n[x] - 1; i > 0; i--) s[x, i] = s[x, i - 1]
		s[x, 0] = t
	}
	BEGIN { c = split(input, v, " "); for (i = 1; i <= c; i++) s["a", i - 1] = v[i]; n["a"] = c; n["b"] = 0 }
	/^sa$/ { swap("a"); next } /^sb$/ { swap("b"); next }
	/^pa$/ { push("b", "a"); next } /^pb$/ { push("a", "b"); next }
	/^ra$/ { rot("a"); next } /^rb$/ { rot("b"); next }
	/^rra$/ { rrot("a"); next } /^rrb$/ { rrot("b"); next }
	{ bad = 1 }
	END {
		if (bad || n["b"] != 0 || n["a"] != c) exit 1
		for (i = 1; i < c; i++) if (s["a", i - 1] + 0 > s["a", i] + 0) exit 1
	}'
}

# $1: flag (may be empty), $2: numbers, $3: max operations (optional)
check_sort()
{
	out=$($BIN $1 $2 2>&1)
	printf '%s\n' "$out" | grep . | replay "$2" || fail "sort [$1] [$2]"
	if [ -n "$3" ] && [ "$(printf '%s\n' "$out" | grep -c .)" -gt "$3" ]; then
		fail "more than $3 operations [$1] [$2]"
	fi
}

count_ops()
{
	$BIN $1 $2 | grep -c .
}

# --adaptive ($1: numbers) must not need more operations than strategy $2
check_adaptive()
{
	[ "$(count_ops --adaptive "$1")" -le "$(count_ops $2 "$1")" ] \
		|| fail "adaptive worse than $2 [$(echo $1 | wc -w) numbers]"
}

# sorted numbers with a few pairs swapped
nearly_sorted()
{
	awk -v n="$1" 'BEGIN { srand(7); for (i = 0; i < n; i++) v[i] = i
		for (k = 0; k < n / 20; k++) {
			i = int(rand() * n); j = int(rand() * n)
			t = v[i]; v[i] = v[j]; v[j] = t }
		for (i = 0; i < n; i++) printf "%d ", v[i] }'
}

permutations()
{
	awk -v k="$1" 'function p(pre, used, len,    i) {
		if (len == k) { print pre; return }
		for (i = 1; i <= k; i++)
			if (!index(used, "," i ",")) p(pre " " (i - 3), used i ",", len + 1)
	} BEGIN { p("", ",", 0) }'
}

random_numbers()
{
	awk -v n="$1" -v seed="$2" 'BEGIN { srand(seed)
		while (c < n) { x = int(rand() * 20001) - 10000
			if (!(x in seen)) { seen[x] = 1; printf "%d ", x; c++ } } }'
}

for flag in "" --adaptive --complex --simple; do
	for size in 2 3 4 5; do
		max=""
		if [ "$flag" = "" ] || [ "$flag" = --adaptive ]; then
			max=12
		fi
		while read -r perm; do
			check_sort "$flag" "$perm" $max
		done <<EOF
$(permutations $size)
EOF
	done
	for size in 6 100 500; do
		check_sort "$flag" "$(random_numbers $size 42)"
	done
	check_sort "$flag" "2147483647 -2147483648 0"
	check_sort "$flag" "1 -2"
	for sorted in "1" "1 2 3" "-5 0 1 2 3 4 5 6"; do
		[ -z "$($BIN $flag $sorted 2>&1)" ] || fail "sorted input prints [$flag] [$sorted]"
	done
	for bad in "1 1" "1 a" "+" "2147483648"; do
		[ "$($BIN $flag $bad 2>&1 >/dev/null)" = Error ] || fail "no Error [$flag] [$bad]"
	done
done

for size in 6 100 500; do
	check_adaptive "$(random_numbers $size 42)" --simple
done
check_adaptive "$(random_numbers 1000 42)" --complex
check_adaptive "$(nearly_sorted 1000)" --simple
check_sort --adaptive "$(nearly_sorted 1000)"
check_sort --adaptive "$(random_numbers 1000 42)"

if command -v valgrind >/dev/null 2>&1; then
	for flag in "" --complex --simple; do
		valgrind -q --leak-check=full --error-exitcode=9 $BIN $flag 5 2 -7 9 1 3 8 \
			>/dev/null 2>&1 || fail "memory leak [$flag]"
	done
else
	echo "valgrind not found: leak check skipped"
fi

if [ "$fails" -ne 0 ]; then
	printf '%s check(s) failed\n' "$fails"
	exit 1
fi
printf '\033[32mOK! push_swap end-to-end tests passed.\033[0m\n'
