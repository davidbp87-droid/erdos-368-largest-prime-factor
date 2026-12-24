Subject: Erdős #368 — finite partial: exact census of F(n)≤200 for n≤10^10, ratio record 0.068972690

Dear reviewers,

I submit a finite partial result on Erdős Problem #368 (largest prime factor
F(n) of n(n+1)). The problem remains open; this is not a complete solution,
not an asymptotic improvement, and not a prize claim.

Result: generating all 200-smooth integers ≤10^10+1 (38,664,040) and taking
consecutive pairs gives the complete list of n≤10^10 with F(n)≤200:
12,149 with F(n)≤100 and 155,021 with F(n)≤200 (full list in the repository).
The minimum of F(n)/(log n)^2 on [100,10^10] is 0.068972690 at
n=1,611,308,699, F(n)=31 (any F(n)>200 gives ratio >0.377 in this range).

Prior record: OEIS A074399 b-file to n=10,000; Erdős Problem a Day July 2026
report gives the exact F(n)<100 smoothness table (Luca–Najman). Searches of
OEIS including b-files, Zenodo/DataCite, arXiv/December 2026 claims and
erdosproblemaday on 2026-12-24 found no F(n)≤200 census to 10^10 and no
ratio-record table; this is a dated search result, not a priority proof.

Repository: https://github.com/davidbp87-droid/erdos-368-largest-prime-factor (commit 6db2b1a)
Verification: second implementation (segmented largest-prime-factor sieve)
agrees at 10^8 on all counts and records; a trial-division verifier checks
every listed row; negative controls included; clean-copy rerun passed.

Consent to publish: yes.
AI disclosure: prepared with Muse Spark 1.3. I, David Balsa,
authorised and directed the work and did not personally check the
mathematics. Not peer reviewed.

David Balsa <davidbp87@gmail.com>
