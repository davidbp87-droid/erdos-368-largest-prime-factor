# Erdős Problem #368 — finite census of record-small largest prime factors

**Status: finite partial result only. Problem #368 remains open; no complete
solution and no prize claim.**

For $F(n)$ = largest prime factor of $n(n+1)$ (OEIS A074399), Erdős conjectured
$F(n)\gg(\log n)^2$ for all $n$, with $F(n)<(\log n)^{2+\varepsilon}$ infinitely
often for every $\varepsilon>0$. The best unconditional lower bound is far
weaker (Pastén: $F(n)\gg(\log\log n)^2/\log\log\log n$). Related
prior work that should be cited here (reviewer, 25 Dec 2026):
Conrey, Holmstrom & McLaughlin, arXiv:1212.5161.

## Result (exact, reproducible)

Generating all 200-smooth integers $\le 10^{10}+1$ (38,664,040 of them) and
taking consecutive pairs gives the **complete list of $n\le10^{10}$ with
$F(n)\le200$**:

- $\#\{n\le10^{10}:F(n)\le100\}=12{,}149$
- $\#\{n\le10^{10}:F(n)\le200\}=155{,}021$ (full list in `data/pairs-1e10-b200.csv`)

Record-small values of $F(n)/(\log n)^2$ for $100\le n\le10^{10}$ end with

| n | F(n) | F(n)/(log n)^2 |
|---|---|---|
| 5,909,760 | 19 | 0.078152612 |
| 11,859,210 | 19 | 0.071611911 |
| 1,611,308,699 | 31 | 0.068972690 |

The last is the global minimum of $F(n)/(\log n)^2$ on $[100,10^{10}]$:
any $n$ with $F(n)>200$ has ratio $>200/(\log10^{10})^2>0.377$.
Decade minima are in `logs/smooth-1e10.log`.

## Novelty check (2026-12-24)

OEIS A074399 b-file covers $n\le10{,}000$. The Erdős Problem a Day July 2026
report gives the exact smoothness table through prime bound 97 (via
Luca–Najman), i.e. the $F(n)<100$ regime, not a census at bound 200 to
$10^{10}$ nor ratio records. Searches of OEIS (incl. b-files), Zenodo/DataCite,
arXiv/December 2026 claims and erdosproblemaday on 2026-12-24 found no
$F(n)\le200$ census to $10^{10}$ and no ratio-record table. This is a dated
search result, not a priority proof. A December 2026 Zenodo claim of an
effective bound $F(n)\ge0.1596\log n-6.32$ does not affect this census.

## Reproduce

```sh
./run_all.sh          # rebuilds, reruns at 10^8, cross-checks two implementations
python3 verify.py data/pairs-1e10-b200.csv   # verifies every row by trial division
gcc -O3 -o smooth2 src/smooth2.c -lm && nice -n 10 ./smooth2 10000000000 200 pairs.csv
```

## Verification

- Second implementation: segmented largest-prime-factor sieve (`src/census.c`)
  agrees with the smooth-generation census at $10^8$ on all counts
  (9,487 / 71,034 / 431,954 / 1,237,460 for $F\le100,200,500,1000$) and records.
- `verify.py` re-factors every listed $n,n+1$ by trial division, recomputes
  counts/records, checks OEIS A074399 initial terms, and includes a negative
  control (mutated $F$ is rejected).
- Clean-copy test: package copied to a fresh directory, `run_all.sh` rerun.

## References

- Conrey, Holmstrom and McLaughlin, arXiv:1212.5161
  (related prior work on largest prime factors, cited at the
  reviewer's request).

## Disclosure

Prepared with AI assistance (Muse Spark 1.3) at the direction of
David Balsa, who authorised the work and did not personally check the
mathematics. Not peer reviewed.
