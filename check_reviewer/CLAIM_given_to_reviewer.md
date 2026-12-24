# Claim to review (Erdős problem #80, finite frontier)

M_k(n) = maximum number of edges of a simple graph on n vertices in which every edge lies in at least one
and at most k triangles (book size of every edge between 1 and k).

Claimed values (rows n, columns k = 1..n-2; M_{n-2}(n) = C(n,2) is K_n):

n=12: k=5 -> 48, k=6 -> 54, k=7 -> 55
n=13: 30, 39, 45, 53, 56, 60, 63, 66, 70, 72, 78
n=14: 36, 44, 52, 60, 65, 66, 71, 75, 78, 84, 84, 91
n=15: 45, 51, 60, 66, 75, 75, 79, 84, 90, 91, 96, 98, 105

Method claimed: lower bounds from explicit graphs (witnesses.jsonl, one per cell, "edges" = list of [u,v], vertices 0..n-1);
upper bounds: the CNF produced by enc80.py (n k M+1) is unsatisfiable (CaDiCaL 3.1.1, DRAT proofs checked by drat-trim).
enc80.py uses adjacent-row lexicographic symmetry breaking (row i >=lex row i+1, columns i,i+1 removed).

Known published values used as controls (from other people): n=9: 18,21,27,28,30,32,36; n=10: 18,26,31,33,36,40,40,45;
n=11: 21,30,36,40,42,45,48,50,55; n=12: k=2 -> 36, k=3 -> 40, k=4 -> 48, k=8 -> 60, k=9 -> 60;
k=1 column: M_1(n) = 3*A400028(n), A400028 = 0,0,0,1,1,2,2,3,4,6,6,7,9,10,12,15,15,... (offset n=0).
