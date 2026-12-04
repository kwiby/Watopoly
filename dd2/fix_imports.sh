#!/bin/bash
# Moves library imports (import <...>;) above all other imports in every .cc file.
for f in *.cc; do
    awk '
        { line[NR] = $0 }
        /^[[:space:]]*(export[[:space:]]+)?import[[:space:]]*</ { lib[++n] = $0; isLib[NR] = 1 }
        /^[[:space:]]*(export[[:space:]]+)?import[[:space:]<:]/ { if (!first) first = NR }
        END {
            for (i = 1; i <= NR; i++) {
                if (i == first) for (j = 1; j <= n; j++) print lib[j]
                if (!isLib[i]) print line[i]
            }
        }' "$f" > "$f.tmp"
    if cmp -s "$f" "$f.tmp"; then rm "$f.tmp"; else mv "$f.tmp" "$f"; echo "Reordered $f"; fi
done
