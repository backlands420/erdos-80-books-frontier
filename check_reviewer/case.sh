#!/bin/bash
# case.sh n k E D : reviewer's independent encoding (myenc.py), one max-degree case, kissat
n=$1;k=$2;E=$3;D=$4; f=c_n${n}_k${k}_E${E}_D${D}.cnf
python3 /tmp/rev80/mine/myenc.py $n $k $E $D $f; t0=$(date +%s)
timeout 10800 ../tools/kissat -q $f > /dev/null; r=$?
echo "n=$n k=$k E=$E D=$D rc=$r t=$(( $(date +%s)-t0 ))s" >> cases.log; rm -f $f
