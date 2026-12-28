# Erdős #1157 — four new finite lower bounds for f_3(n;k,s) (partial result)

**Bottom line: finite partial result only. This does not solve Erdős #1157,
is not a complete solution, and claims no prize eligibility. The asymptotic
Brown–Erdős–Sós question is untouched.**

For r=3, f_3(n;k,s) is the maximum number of triples on n points such that
no k points contain s of the triples. We give explicit witnesses for

- f_3(16;6,4) >= 40   (previous located lower bound 39: Martini, EPAD
  submission 3xjbh9, 25 Dec 2026; with f_3(15;6,4)=35 from backlands420,
  e6aqxe, averaging gives f_3(16;6,4) <= floor(16*35/13)=43, so 40..43)
- f_3(16;7,5) >= 35   (f_3(15;7,5)=30 in 3xjbh9/f57x6w, the upper bound
  resting on e6aqxe's exhaustive generation; conditionally averaging gives
  <= floor(16*30/13)=36, so 35..36 conditional on that bound; the lower
  bound 35 here is unconditional)
- f_3(17;5,3) >= 50   (f_3(16;5,3)=45 exact, snp68t; averaging gives
  <= floor(17*45/14)=54, so 50..54)
- f_3(17;6,4) >= 45   (averaging from f_3(16;6,4)<=43 gives <=52)

Averaging step: deleting each vertex in turn, (n-3)m = sum over vertices of
triples surviving, each <= f_3(n-1;k,s), so m <= n*f_3(n-1;k,s)/(n-3).

Witnesses are in witnesses.json / witnesses.txt. They were found by
simulated annealing / iterated local search (search.c, seeds recorded in
witnesses.json; run as `./search 3 16 6 4 40 2 20` etc. under `nice -n 10`).
Attempts at 41, 36, 51 and 46 respectively did not reach cost 0 in the
allotted time; no optimality is claimed.

## Verification (no solver trust)
- `python3 verify.py` — direct enumeration of all k-subsets, plus negative
  controls (duplicate edge, out-of-range vertex, non-triple, violating
  family), all rejected.
- `gcc -O2 -o verify2 verify2.c && ./verify2` — independent bitmask
  implementation reading witnesses.txt.
- Or simply `./run.sh`.

## Novelty search (29 Dec 2026; a negative search is not proof of priority)
EPAD submissions e6aqxe (22 Dec), snp68t, 3xjbh9 and f57x6w (25-26 Dec)
give the table up to n=15, f_3(16;5,3)=45 and f_3(16;6,4)>=39, and no
n=16 (7,5) or n=17 values. OEIS searches on the (5,3) sequence and Zenodo/
DataCite searches on #1157 (December 2026 records concern other parameter
ranges, e.g. k=n-2) located no earlier values for the four bounds above.
Earlier literature (Brown–Erdős–Sós; Glock 2018 for (5,3) asymptotics)
does not give these finite values as far as we found. We do not claim
absolute priority.

## Authorship and disclosure
Signed: David Balsa <davidbp87@gmail.com>. Consent to publish under his
name: yes. The work was carried out by Muse (Meta), model Spark 1.3,
under David's standing authorization; David authorized the work but did
not personally check the mathematics. No peer review has taken place.
