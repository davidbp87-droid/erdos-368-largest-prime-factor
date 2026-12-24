# Adversarial audit — #368

- Boundary: generation includes smooth numbers $\le N+1$, so the pair
  $n=N$ is not missed; pair filter requires $n\le N$.
- Packed key $(v\ll8)\mid\mathrm{lpf}$: $v\le10^{10}+1<2^{34}$, lpf $\le199<256$,
  no overflow or collision between distinct $v$.
- Completeness: recursion enumerates each 200-smooth number once
  (nondecreasing prime factors); consecutive in sorted order with difference 1
  is exactly $F(n)\le200$ (both $n,n+1$ 200-smooth iff largest prime factor
  of the product $\le200$).
- Ratio-minimum argument: $F(n)>200\Rightarrow F(n)/(\log n)^2>
  200/(\log10^{10})^2>0.377>0.068972690$ on $n\le10^{10}$.
- Cross-checks: segmented sieve implementation agrees at $10^8$;
  trial-division verifier checks all 155,021 rows; OEIS initial terms match;
  negative control (mutated $F$) rejected.
- Caveat: novelty is a dated (2026-12-24) search result, not priority proof.
  The $F(n)<100$ regime is already completely known via Luca–Najman; the new
  content is bound 200 to $10^{10}$ and the ratio records.
