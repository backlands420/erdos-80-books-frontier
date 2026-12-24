#!/bin/bash
# row.sh n k lo : finds max E (starting at lo known SAT) by stepping up
n=$1;k=$2;E=$3
while true; do r=$(./run.sh $n $k $((E+1))); echo "$r" >> rowlog.txt; if echo "$r"|grep -q UNSAT; then echo "M_${k}($n)=$E  [$r]"; break; fi; E=$((E+1)); done
