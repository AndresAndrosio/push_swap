#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
printf 'Error\n' >"$tmp/error"
count=0

fail() {
    printf 'Failed: ./push_swap' >&2
    printf ' %q' "$@" >&2
    printf '\n' >&2
    exit 1
}

run() {
    ./push_swap "$@" >"$tmp/out" 2>"$tmp/err" || fail "$@"
    ((++count))
}

invalid() {
    run "$@"
    [[ ! -s $tmp/out ]] && cmp -s "$tmp/error" "$tmp/err" || fail "$@"
}

# Give checker_linux the same values without flags, grouping or padding.
valid() {
    local -a numbers
    local strategy=$1
    read -ra numbers <<<"$2"
    shift 2
    run "$@"
    if [[ $strategy == - ]]; then
        [[ ! -s $tmp/err ]] || fail "$@"
    else
        grep -Fq "[bench] strategy: $strategy (" "$tmp/err" || fail "$@"
    fi
    [[ $(./checker_linux "${numbers[@]}" <"$tmp/out") == OK ]] || fail "$@"
}

run
[[ ! -s $tmp/out && ! -s $tmp/err ]] || fail
printf -v pad '%04096d' 0
valid - '2147483647 -2147483648' 2147483647 -2147483648
valid - '2147483647 0 -2147483648' "  +${pad}2147483647  -$pad " "-${pad}2147483648"
valid - '1 -1 0' "+${pad}1 -00001 +0"
values='3 1 5 -2 0 4'
args=('3  +01' 5 ' -2 0  4 ')
valid adaptive "$values" --bench "${args[@]}"
for mode in simple medium complex adaptive; do
    valid - "$values" "--$mode" "${args[@]}"
    valid "$mode" "$values" --bench "--$mode" "${args[@]}"
    valid "$mode" "$values" "--$mode" --bench "${args[@]}"
    invalid "--$mode" "--$mode" 2 1
done

for bad in 2147483648 +2147483648 -2147483649 10000000000 18446744073709551616 \
    -18446744073709551617 9999999999999999999999999999999999999999 \
    "+${pad}2147483648" "-${pad}2147483649" + - ++2 1-2 abc; do
    invalid "$bad"
    invalid --bench 3 "2 $bad 1"
done
invalid '' 1
invalid 2 '   ' 1
invalid '0 -000'
invalid '2 +0001' 1
invalid --bench
invalid --simple --bench
invalid --bench --bench 2 1
invalid --simple --medium 2 1
invalid --adaptive --bench --complex 2 1
invalid --unknown --simple 2 1
invalid --benchx 2 1
invalid --simplex 2 1
invalid 3 --bench 2 1
invalid 3 --simple 2 1
invalid 2 1 --bench
invalid --medium 3 --bench 2 1
invalid --bench '3 2' --simple 1
invalid '3 --bench 2' 1
printf 'Parser validation: %d cases passed\n' "$count"
