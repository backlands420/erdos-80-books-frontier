#!/bin/bash
# rowpar.sh n "k:lo k:lo ..."  runs rows in parallel (4), output to rows_n$n.log
n=$1; shift
for kl in $@; do echo $kl; done | xargs -P${P:-4} -I{} bash -c 'k=${1%%:*}; lo=${1##*:}; ./row.sh '$n' $k $lo' _ {} >> rows_n$n.log 2>&1
