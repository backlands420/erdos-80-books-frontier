#!/bin/bash
# runB.sh n k E : second encoding, all max-degree cases, kissat
n=$1;k=$2;E=$3; d=runsB; mkdir -p $d; res=UNSAT; t0=$(date +%s.%N)
D0=$(( (2*E + n - 1)/n ))
for D in $(seq $D0 $((n-1))); do f=$d/n${n}_k${k}_E${E}_D$D.cnf; python3 enc80b.py $n $k $E $D $f; tools/kissat -q $f > $f.out; r=$?; if [ $r = 10 ]; then res="SAT(D=$D)"; break; fi; [ $r = 20 ] || res="ERR$r"; done
echo "B n=$n k=$k E=$E $res t=$(echo "$(date +%s.%N)-$t0"|bc)"
