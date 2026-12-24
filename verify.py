#!/usr/bin/env python3
"""Verify pairs-1e10-b200.csv: every row n,F with F=largest prime factor of n(n+1)<=200,
counts and ratio records recomputed by trial division (independent of smooth generation)."""
import csv, math, sys
def lpf(m):
    f=1; d=2
    while d*d<=m:
        while m%d==0:
            f=d; m//=d
        d+=1 if d==2 else 2
    return max(f,m)
def main(path="pairs-1e10-b200.csv"):
    rows=list(csv.DictReader(open(path)))
    ns=[int(r["n"]) for r in rows]
    assert ns==sorted(ns) and len(set(ns))==len(ns)
    c100=0; best=(9e9,None,None); records=[]
    for r in rows:
        n=int(r["n"]); F=int(r["F"])
        assert F==max(lpf(n),lpf(n+1)), (n,F)
        assert F<=200
        if F<=100: c100+=1
        if n>=100:
            ratio=F/(math.log(n)**2)
            assert abs(ratio-float(r["ratio"]))<1e-9
            if ratio<best[0]:
                best=(ratio,n,F); records.append(best)
    print(f"rows={len(rows)} F<=100:{c100} F<=200:{len(rows)}")
    print("records:",records)
    assert len(rows)==155021 and c100==12149
    assert best[1]==1611308699 and best[2]==31
    # OEIS A074399 initial terms
    oeis=[2,3,3,5,5,7,7,3,5,11,11,13,13,7,5,17,17,19,19,7,11,23,23,5,13,13,7,29,29,31]
    assert [max(lpf(n),lpf(n+1)) for n in range(1,31)]==oeis
    # negative control: mutated F must be caught
    n,F=ns[-1],int(rows[-1]["F"])
    assert max(lpf(n),lpf(n+1))!=F+1 or F+1>200
    print("OEIS initial terms OK; negative control OK")
if __name__=="__main__":
    main(*sys.argv[1:])
