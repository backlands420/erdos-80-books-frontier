#!/usr/bin/env python3
"""witness.py n k E : solve the SAT instance at E with cadical, extract the graph, check it
directly (every edge in 1..k triangles, >=E edges), print edge list as JSON line."""
import sys, subprocess, json, itertools
n, k, E = map(int, sys.argv[1:4])
f = f"runs/w_n{n}_k{k}_E{E}.cnf"
subprocess.run(["python3", "enc80.py", str(n), str(k), str(E), f], check=True, stderr=subprocess.DEVNULL)
r = subprocess.run(["tools/cadical", "-q", f], capture_output=True, text=True)
assert "s SATISFIABLE" in r.stdout, r.stdout[:200]
val = set()
for line in r.stdout.splitlines():
    if line.startswith("v "):
        for t in line[2:].split():
            t = int(t)
            if t > 0: val.add(t)
edges = []
for line in open(f + ".map"):
    u, v, var = map(int, line.split())
    if var in val: edges.append((u, v))
A = [[0] * n for _ in range(n)]
for u, v in edges: A[u][v] = A[v][u] = 1
for u, v in edges:
    b = sum(A[u][w] and A[v][w] for w in range(n))
    assert 1 <= b <= k, (u, v, b)
assert len(edges) >= E
print(json.dumps({"n": n, "k": k, "edges_count": len(edges), "edges": edges}))
