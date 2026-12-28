# Search log (29 Dec 2026, nice -n 10, single machine)
- CP-SAT (OR-Tools) pilots on f_4(10;6,3), f_4(10;7,4), f_3(16;6,4) only
  matched known lower bounds in 60 s each; not used for the claims.
- SA/ILS (search.c): cost = sum over k-sets of C(count,s); swap moves.
  f_3(16;6,4)=40 found seed 2 (restart 1); 41 not found (seed 3, cost>=5).
  f_3(16;7,5)=35 found seed 5; 36 not found (cost>=2).
  f_3(17;5,3)=50 found seed 5; 51 not found (cost>=3).
  f_3(17;6,4)=45 found seed 4; 46 not found (cost>=3), 47 cost>=8.
- Also explored and not claimed: #1208 15 points in 19x19 grid (SA best
  3 collisions, CP-SAT UNKNOWN in 120 s), f_4 intervals (cost>=3).
