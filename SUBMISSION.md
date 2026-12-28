Problem: 1157
Claim: a verified partial result (finite lower bounds; not a solution)
Name: David Balsa <davidbp87@gmail.com>
Consent: yes, you may publish it under my name.
Tools: Muse (Meta), model Spark 1.3, wrote the search (C simulated
annealing), both verifiers and this text, under my standing authorization.
I authorized the work but did not personally check the mathematics.
No peer review.

Write-up: For f_3(n;k,s), the most triples on n points with no s triples
inside any k points, explicit witnesses (in the repository) prove
f_3(16;6,4) >= 40 (improving the located 39 of Martini's 25 Dec submission;
interval now 40..43 by averaging from f_3(15;6,4)=35),
f_3(16;7,5) >= 35 (35..36 conditional on the cited f_3(15;7,5)<=30),
f_3(17;5,3) >= 50 (50..54 from f_3(16;5,3)=45), and
f_3(17;6,4) >= 45 (<=52). Finite cases only; the asymptotic problem is
untouched and no optimality is claimed. Check: `python3 verify.py`
(stdlib, enumerates all k-subsets, negative controls included) and an
independent C bitmask verifier `./verify2`; or `./run.sh`. Novelty:
searches on 29 Dec 2026 of EPAD December submissions, OEIS and
Zenodo/DataCite located no earlier values; a negative search is not proof
of priority. Repository: https://github.com/davidbp87-droid/erdos-1157-f3-lower-bounds
