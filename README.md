# Erdős #80 (and #600): M_2(n) for n = 13, 14, 15 and M_3(n) for n = 14, 15

Partial, computer-assisted result. The asymptotic questions of Erdős #80 / #600 are untouched.

## Definition

`M_k(n)` = maximum number of edges of a simple graph on `n` vertices in which every edge lies in
at least one and at most `k` triangles (book size of every edge between 1 and k). This is the
notation of the erdosproblemaday.com working report on #80; for #600, `e(n,r) = M_{r-1}(n) + 1`.

## New values

| cell | value | #600 form |
|---|---|---|
| M_2(13) | **39** | e(13,3) = 40 |
| M_2(14) | **44** | e(14,3) = 45 |
| M_2(15) | **51** | e(15,3) = 52 |
| M_3(14) | **52** | e(14,4) = 53 |
| M_3(15) | **60** | e(15,4) = 61 |

These are the two hardest columns (k = 2, 3). Before this work the k = 2 column was known to n = 12
(David Balsa, #80 submission nm3i3h; Alp Albayrak's e(n,3) table to n = 12) and the k = 3 column to n = 13
(Albayrak's e(n,4) table).

## Full rows computed, and agreement with earlier work

We computed every cell of the rows n = 12, 13, 14, 15 (k = 1 … n−2):

| n | M_1 … M_{n−2} |
|---|---|
| 12 | 27, 36, 40, 48, 48, 54, 55, 60, 60, 66 |
| 13 | 30, **39**, 45, 53, 56, 60, 63, 66, 70, 72, 78 |
| 14 | 36, **44**, **52**, 60, 65, 66, 71, 75, 78, 84, 84, 91 |
| 15 | 45, **51**, **60**, 66, 75, 75, 79, 84, 90, 91, 96, 98, 105 |

All non-bold cells were already published, and all agree with ours: k = 1 is 3·OEIS A400028; the n = 12 row is
David Balsa's #600 submission me24gk (24 Dec 2026, row first listed by Albayrak); the cells with k ≥ 4, and k = 3 at
n = 13, appear as exact values e(n,k+1) in Alp Albayrak's repository alpalbayrak91-boop/erdos-kucuk-degerler
(file erdos_600_r3_r4_small_values.py; 37 of our cells are there, 0 disagreements). Our runs give these known cells an
independent check with DRAT certificates.

## Method

* **Lower bounds:** one explicit graph per cell in `witnesses.jsonl` (vertices 0…n−1, edge list).
  `python3 check_witnesses.py` checks edge count and that every edge is in 1…k triangles (pure Python).
* **Upper bounds:** `enc80.py n k E out.cnf` writes a CNF that is satisfiable iff (up to isomorphism) there is a
  graph with ≥ E edges and every edge in 1…k triangles: triangle variables t_abc ⇔ x_ab ∧ x_ac ∧ x_bc,
  per edge "x_uv → some triangle" and a sequential counter "at most k triangles", a totalizer for "at least E
  edges", and adjacent-row lexicographic symmetry breaking (row i ≥lex row i+1 with columns i, i+1 removed; the
  complement mirror of the sb_ℓ constraint of Codish–Miller–Prosser–Stuckey, Constraints 2019).
  For every cell, E = M+1 is UNSAT: CaDiCaL 3.1.1 produced a DRAT proof and **drat-trim verified all 36 proofs**
  (`logs/drat_proofs.log`, with CNF SHA-256 prefixes; `prove.sh n k E` regenerates and re-checks one cell).
  Largest proof: n=14, k=2 (131 MB, 138 s to solve, 133 s to check) — all cells take minutes at most.
* **Second encoding** (`enc80b.py`, `runB.sh`, written separately): common-neighbour variables, totalizers only on
  present edges, sequential counters, no lexicographic constraints, case split on the maximum degree D
  (vertex 0 has degree D and N(0) = {1..D}); solver kissat 4.0.5. It agrees (SAT at M, UNSAT at M+1) on every
  n = 12 cell, every n = 13 cell, and n = 14 for k = 4, 5, plus SAT checks at n = 14, k = 6, 7 (`logs/B_results.txt`). The reviewer's own encoding (`check_reviewer/myenc.py`, max-degree case split with monotone degrees, kissat; driver `check_reviewer/case.sh`) was then run on the new cells: every max-degree case is UNSAT for M_3(14)+1 = 53 and M_3(15)+1 = 61, so those two cells are confirmed by two independent encodings; for M_2(14)+1 = 45 and M_2(15)+1 = 52 all cases D ≥ 8 are UNSAT and the last case D = 7 was stopped unfinished after about 70 minutes of kissat (`logs/indep_cases.log`); for these two cells the DRAT proofs of the first encoding are the certificate.
* **Controls:** the same programs reproduce the published rows n = 9, 10, 11 and the published n = 12 cells, and
  the k = 1 column equals 3·A400028(n) for n = 12…16.

## Independent blind review (`check_reviewer/`)

A separate Claude agent, given only the claim, the encoder and the witnesses, wrote its own programs:
* its own witness checker: all 36 witnesses pass;
* an exhaustive test that the symmetry breaking keeps at least one labelling of every isomorphism class for
  n ≤ 8 (`sbtest.c`: 12,346/12,346 classes at n = 8), and a model-count comparison of the CNF with brute force
  on 10 small instances (identical);
* its own encoding (Batcher sorting network for the edge count, totalizers, max-degree case split with
  monotone degrees inside the blocks, kissat): UNSAT at M+1 for **all ten n = 13 cells** and for
  n=14 k=8,9,10,11 and n=15 k=9,11,12; three further cells timed out in its time budget;
* a non-SAT brute force (`brute.c`) reproducing n = 7…10.
No error was found.

## Reproduce

Build CaDiCaL, kissat and drat-trim from their GitHub sources, place the binaries in `tools/`, then e.g.
```
./run.sh 13 2 39     # SAT
./run.sh 13 2 40     # UNSAT
./prove.sh 13 2 40   # DRAT proof + drat-trim
python3 witness.py 13 2 39
python3 check_witnesses.py
./runB.sh 13 2 40    # second encoding
```

AI disclosure: Claude Opus (Anthropic) chose the problem, wrote the programs, ran them and wrote this text; a
second Claude agent reviewed it blind. No human mathematician checked it.

## Second session (independent recheck, 24 Dec 2026)

A separate session, on another machine and without the authors' conversation, wrote its own witness checker: all 36 graphs in `witnesses.jsonl` are simple, have exactly the claimed number of edges, and every edge lies in 1…k triangles (36/36). It also checked that `logs/drat_proofs.log` reports 36 verified proofs. It did not rerun the SAT solvers or drat-trim.
