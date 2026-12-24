#!/usr/bin/env python3
"""Standalone check of witnesses.jsonl: for each line, the graph on n vertices has the stated number
of distinct edges and every edge lies in at least 1 and at most k triangles. Pure Python."""
import json, sys
fn = sys.argv[1] if len(sys.argv) > 1 else "witnesses.jsonl"
ok = 0
for line in open(fn):
    w = json.loads(line); n, k = w["n"], w["k"]
    E = {tuple(sorted(e)) for e in w["edges"]}
    assert len(E) == len(w["edges"]) == w["edges_count"]
    assert all(0 <= a < b < n for a, b in E)
    nb = [set() for _ in range(n)]
    for a, b in E: nb[a].add(b); nb[b].add(a)
    books = [len(nb[a] & nb[b]) for a, b in E]
    assert min(books) >= 1 and max(books) <= k, (n, k)
    print(f"n={n} k={k} edges={len(E)} book sizes {min(books)}..{max(books)} OK"); ok += 1
print(f"{ok} witnesses OK")
