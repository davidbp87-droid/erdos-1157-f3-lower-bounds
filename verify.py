#!/usr/bin/env python3
"""Independent verifier (implementation 1: direct subset enumeration)."""
import json, itertools, sys, copy
def check(claim):
    n,k,s,E = claim["n"],claim["k"],claim["s"],[tuple(sorted(e)) for e in claim["edges"]]
    assert len(E)==claim["lower_bound"], "edge count"
    assert len(set(E))==len(E), "duplicate edge"
    for e in E:
        assert len(e)==3 and len(set(e))==3, "edge not a triple"
        assert all(0<=v<n for v in e), "vertex out of range"
    mx=0
    for S in itertools.combinations(range(n),k):
        ss=set(S); c=sum(1 for e in E if set(e)<=ss); mx=max(mx,c)
        assert c<=s-1, f"violation: {c} triples in {S}"
    return mx
def main():
    data=json.load(open("witnesses.json"))
    for cl in data["claims"]:
        mx=check(cl)
        print(f"f_3({cl['n']};{cl['k']},{cl['s']}) >= {cl['lower_bound']}  max-in-{cl['k']}-set={mx} (allowed {cl['s']-1})  PASS")
    # negative controls
    base=data["claims"][0]
    bad=copy.deepcopy(base); bad["edges"][1]=bad["edges"][0]
    try: check(bad); print("NEG duplicate: NOT REJECTED"); return 1
    except AssertionError: print("NEG duplicate edge rejected")
    bad=copy.deepcopy(base); bad["edges"][0]=[0,1,99]
    try: check(bad); print("NEG range: NOT REJECTED"); return 1
    except AssertionError: print("NEG out-of-range rejected")
    bad=copy.deepcopy(base); bad["edges"][0]=[0,1,1]
    try: check(bad); print("NEG triple: NOT REJECTED"); return 1
    except AssertionError: print("NEG non-triple rejected")
    bad={"n":16,"k":6,"s":4,"lower_bound":4,"edges":[[0,1,2],[0,1,3],[0,2,3],[1,2,3]]}
    try: check(bad); print("NEG violation: NOT REJECTED"); return 1
    except AssertionError: print("NEG violating family (4 triples in 4 points) rejected")
    print("ALL PASS"); return 0
if __name__=="__main__": sys.exit(main())
