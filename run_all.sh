#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O3 -o /tmp/smooth2_368 src/smooth2.c -lm
gcc -O3 -o /tmp/census_368 src/census.c -lm
nice -n 10 /tmp/smooth2_368 100000000 200 /tmp/pairs-1e8.csv > /tmp/smooth-1e8.out 2>/dev/null
nice -n 10 /tmp/census_368 100000000 > /tmp/census-1e8.out
grep -q "pairs F<=100: 9487 F<=200: 71034" /tmp/smooth-1e8.out
grep -q "counts 9487 71034 431954 1237460" /tmp/census-1e8.out
grep -q "record n=11859210 F=19" /tmp/smooth-1e8.out
grep -q "record n=11859210 F=19" /tmp/census-1e8.out
python3 verify.py data/pairs-1e10-b200.csv
echo "ALL CHECKS PASSED #368"
