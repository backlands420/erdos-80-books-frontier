#!/bin/bash
# run.sh n k E  -> SAT/UNSAT, time
n=$1;k=$2;E=$3; d=runs; if [ $E -gt $((n*(n-1)/2)) ]; then echo "n=$n k=$k E=$E s UNSATISFIABLE (E>C(n,2))"; exit; fi; mkdir -p $d; f=$d/n${n}_k${k}_E${E}
python3 enc80.py $n $k $E $f.cnf 2>/dev/null
s=$(date +%s.%N); tools/cadical -q $f.cnf > $f.out; r=$?; e=$(date +%s.%N)
echo "n=$n k=$k E=$E rc=$r $(grep '^s ' $f.out) t=$(echo "$e-$s"|bc)"
