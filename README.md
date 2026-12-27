# Erdős Problem #419: census of tau(m!)/tau((m-1)!) to m = 10^8

## Claim (finite partial advance; not a solution of #419, no prize claim)

For r(m) = tau(m!)/tau((m-1)!) (tau = divisor count), exact census over
2 <= m <= 10^8 (`data.csv`): r(m) <= 2 throughout, with r(m) = 2 for
exactly 5,761,456 values of m (= pi(10^8)+1: every prime m, plus m = 4).
Closest approaches to the limit points 1 and 1+1/k (k = 2..10; k = 1 is
the value 2, attained at every prime, and 1+1/3 = 4/3 is attained
exactly at m = 16):

| target | best m | r(m) | distance |
|---|---|---|---|
| 1 | 95551488 | 1.000000303501386218 | 3.035014e-07 |
| 3/2 | 99999982 | 1.500000015000005250 | 1.500001e-08 |
| 4/3 | 16 | 4/3 exactly | 0 |
| 5/4 | 99999932 | 1.250000025000021250 | 2.500002e-08 |
| 6/5 | 99999995 | 1.200000048000017280 | 4.800002e-08 |
| 7/6 | 99999786 | 1.166666701666748100 | 3.500008e-08 |
| 8/7 | 99999851 | 1.142857211428693486 | 6.857155e-08 |
| 9/8 | 99999992 | 1.125000033750008775 | 3.375001e-08 |
| 10/9 | 99999909 | 1.111111155555604444 | 4.444449e-08 |
| 11/10 | 99999910 | 1.100000055000063030 | 5.500006e-08 |

Runner-up m and distances are in `data.csv`; the smallest best-vs-runner
gap is about 1e-15 (k = 9), far above the long-double screening error
(~1e-18), and every record m is rechecked in exact rational arithmetic.

## Prior work (declared honestly)

#419 asks for the limit points of tau((n+1)!)/tau(n!); this is resolved:
Erdős–Graham–Ivić–Pomerance (1996) proved they are exactly
{1} union {1+1/k : k >= 1} (Sawhney later rediscovered the argument).
This package is only a finite census; it proves no limit statement.

## Novelty check (2026-12-26)

Checked before computing: OEIS searches for tau(n!) / factorial divisor
sequences (incl. A000005 and b-files in results); Zenodo/DataCite and web
searches for Erdős 419 December-2026 claims; erdosproblemaday submissions
for #419. No earlier census of r(m) to 10^8 or record table as above was
located in those sources. Absence of a located source is not proof none
exists; no priority claim is made.

## Method and exactness

r(m) = prod_{p^e||m} (v_p((m-1)!)+e+1)/(v_p((m-1)!)+1) exactly.
`census419.c` evaluates this for all m <= N by segmented factoring,
maintaining v_p((m-1)!) cumulatively per prime, in long double.
`verify_independent.py` is an independent implementation: exact Fraction
recomputation of every record m, a full exact census to 200,000
(r(m) <= 2 everywhere; record m agree with the C census at that bound),
and negative controls (r(6) = 15/8, r(16) = 4/3, r(prime) = r(4) = 2).

## Reproduce

    ./run.sh
    gcc -O3 -o census419 census419.c -lm && nice -n 10 ./census419 100000000

Not peer reviewed.

## Reviewer note (2026-12-27)

The Erdős Problem a Day reviewer reproduced the census to 100,000,000
line for line. As requested, `data.csv` was regenerated on 2026-12-27
from `census419.c` in this repository (`nice -n 10 ./census419
100000000`); the only change from the previous file is the first line's
label, `pi=5760226` becoming `primes_gt_sqrt=5760226`. All record rows
are unchanged.
