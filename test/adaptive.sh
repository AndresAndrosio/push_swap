#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
trap 'echo "FAILED: $case_name (line $LINENO)" >&2' ERR

checker=${CHECKER:-./checker_linux}
if [[ ! -e $checker && -x test/checker_linux ]]; then
    checker=test/checker_linux
fi
if [[ ! -e $checker ]]; then
    echo 'checker_linux unavailable; replaying stdout with Python' >&2
    checker=replay
fi

replay() {
    python3 -c '
import sys
a, b = list(map(int, sys.argv[1:])), []
expected = sorted(a)
for line in sys.stdin:
    op = line.rstrip("\n")
    if op == "pa": a.insert(0, b.pop(0))
    elif op == "pb": b.insert(0, a.pop(0))
    else:
        for name, stack in (("a", a), ("b", b)):
            if op in ("s"+name, "ss"): stack[:2] = stack[:2][::-1]
            if op in ("r"+name, "rr"): stack.append(stack.pop(0))
            if op in ("rr"+name, "rrr"): stack.insert(0, stack.pop())
print("OK" if not b and a == expected else "KO")' "$@"
}

check() {
    local strategy=$2
    case_name="${flags[*]:-default}: $1"
    shift 2
    ./push_swap "${flags[@]}" --bench "$@" >"$tmp/ops" 2>"$tmp/bench"
    [[ $("$checker" "$@" <"$tmp/ops") == OK ]]
    grep -Fxq "[bench] strategy: $strategy" "$tmp/bench"
    awk '
        FILENAME == ARGV[1] { count[$0]++; total++; next }
        /total operations:/ { if ($4 != total+0) exit 1; reported = 1 }
        $2 ~ /^(sa|sb|ss|pa|pb|ra|rb|rr|rra|rrb|rrr):$/ {
            sub(/:$/, "", $2)
            if (seen[$2]++ || $3 != count[$2]+0) exit 1
            sum += $3
        }
        END { if (!reported || length(seen) != 11 || sum != total) exit 1 }
    ' "$tmp/ops" "$tmp/bench"
}

rotation='adaptive (rotation) - O(n)'
bubble='adaptive (bubble sort) - O(n)'
radix='adaptive (radix sort) - O(n log n)'
for mode in default --adaptive; do
    flags=()
    if [[ $mode != default ]]; then flags=("$mode"); fi
    for n in 100 500; do
        mapfile -t a < <(seq "$n")
        check "min last $n" "$rotation" "${a[@]:1}" 1
        cmp <(printf 'rra\n') "$tmp/ops"
        check "max first $n" "$rotation" "$n" "${a[@]:0:n-1}"
        cmp <(printf 'ra\n') "$tmp/ops"
        check "left two $n" "$rotation" "${a[@]:2}" 1 2
        cmp <(printf 'rra\nrra\n') "$tmp/ops"
        check "right two $n" "$rotation" "${a[@]: -2}" "${a[@]:0:n-2}"
        cmp <(printf 'ra\nra\n') "$tmp/ops"
        check "single descent $n" "$bubble" 1 3 4 2 "${a[@]:4}"
        (( $(wc -l <"$tmp/ops") == 2*n+2 ))
        check "adjacent swaps $n" "$bubble" 2 1 4 3 "${a[@]:4}"
        (( $(wc -l <"$tmp/ops") == n+2 ))
        check "hard low $n" "$radix" 1 "${a[@]:2}" 2
        ./push_swap --complex 1 "${a[@]:2}" 2 | cmp - "$tmp/ops"
        echo "$case_name: $(wc -l <"$tmp/ops") moves"
    done
    check sorted 'none - O(1)' 1 2 3 4 5 6
    [[ ! -s $tmp/ops ]]
    check 20% 'adaptive (chunk sort) - O(n*sqrt(n))' 4 1 2 3 5 6
    grep -Fxq '[bench] disorder index: 20.00%' "$tmp/bench"
    check 50% "$radix" 8 7 1 2 3 5 4 6
    grep -Fxq '[bench] disorder index: 50.00%' "$tmp/bench"
done

flags=(--simple)
check fixed 'simple (selection sort) - O(n^2)' 2 1 3 4 5 6
flags=(--medium)
check fixed 'medium (chunk sort) - O(n*sqrt(n))' 2 1 3 4 5 6
flags=(--complex)
check fixed 'complex (radix sort) - O(n log n)' 2 1 3 4 5 6
echo 'Adaptive checks passed'
