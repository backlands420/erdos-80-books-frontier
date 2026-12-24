#!/bin/bash
# prove.sh n k E : regenerate CNF (encoding A), solve with DRAT proof, check with drat-trim, delete proof, log
n=$1;k=$2;E=$3; f=proofs/n${n}_k${k}_E${E}
python3 enc80.py $n $k $E $f.cnf 2>/dev/null
t0=$(date +%s); tools/cadical -q $f.cnf $f.drat > $f.out; r=$?; t1=$(date +%s)
sz=$(stat -c %s $f.drat)
v=$(tools/drat-trim $f.cnf $f.drat -t 200000 2>&1 | grep -a -o -E 's (NOT )?VERIFIED' | head -1); t2=$(date +%s)
echo "n=$n k=$k E=$E solve_rc=$r solve_s=$((t1-t0)) drat_bytes=$sz check='$v' check_s=$((t2-t1)) cnf_sha256=$(sha256sum $f.cnf|cut -c1-16)" | tee -a proofs/proofs.log
rm -f $f.drat
