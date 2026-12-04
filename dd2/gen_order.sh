#!/bin/bash
# Run inside the folder with your .cc files. Writes order.txt and syslibs.txt.

S='[[:space:]]'
tmp=$(mktemp -d) || exit 1
trap 'rm -rf "$tmp"' EXIT

# Library headers: every "import <name>;", once each.
sed -nE "s/^$S*(export$S+)?import$S*<([^>]+)>.*/\2/p" *.cc | sort -u > syslibs.txt

# Which file provides each module or partition.
for f in *.cc; do
    sed -nE -e "s/^$S*export$S+module$S+([A-Za-z0-9_.:]+)$S*;.*/\1 $f/p" \
            -e "s/^$S*module$S+([A-Za-z0-9_.]+:[A-Za-z0-9_.]+)$S*;.*/\1 $f/p" "$f"
done > "$tmp/provides"

lookup() { awk -v m="$1" '$1 == m { print $2; exit }' "$tmp/provides"; }

# One "dependency file" pair per import.
missing=0
for f in *.cc; do
    echo "$f $f" >> "$tmp/edges"
    own=$(sed -nE "s/^$S*(export$S+)?module$S+([A-Za-z0-9_.]+).*/\2/p" "$f" | head -n 1)
    needs=$(sed -nE "s/^$S*(export$S+)?import$S+([A-Za-z0-9_.:]+)$S*;.*/\2/p" "$f")

    # An implementation file ("module name;") needs that module's interface.
    if grep -Eq "^$S*module$S+[A-Za-z0-9_.]+$S*;" "$f"; then
        needs="$needs $own"
    fi

    for n in $needs; do
        case $n in :*) n="$own$n" ;; esac
        dep=$(lookup "$n")
        if [ -z "$dep" ]; then
            echo "$f needs '$n', but no file exports it" >&2
            missing=1
        else
            echo "$dep $f" >> "$tmp/edges"
        fi
    done
done
[ "$missing" -eq 0 ] || exit 1

tsort "$tmp/edges" > order.txt 2> "$tmp/err"
if [ -s "$tmp/err" ]; then
    echo "Import cycle found:" >&2
    cat "$tmp/err" >&2
    exit 1
fi

echo "Wrote order.txt and syslibs.txt"
