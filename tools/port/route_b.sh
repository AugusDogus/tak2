#!/bin/sh
# route_b.sh: prints the --press list used by the overnight tests: boot -> New Adventure -> dream arena, then walk and B-mash until frame N
N="${1:-9000}"
P="--press 650:DOWN:1 --press 690:A:3 --press 1200:START:3 --press 1290:DOWN:1 --press 1330:A:3 --press 1600:B:3 --press 1950:A:3 --press 2100:DOWN:1 --press 2140:A:3 --press 3000:SUP:400 --press 3500:SRIGHT:300"
k=0; while [ $((4000 + k * 100)) -lt "$N" ]; do P="$P --press $((4000 + k * 100)):B:3 --press $((4050 + k * 100)):SUP:40"; k=$((k + 1)); done
echo "$P"
