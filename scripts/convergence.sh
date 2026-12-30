mkdir -p results
rm -f results/convergence.jsonl

steps=64
for n in 15 31 63 127 255
do
    ./bin/heat --n $n --r 0.2 --steps $steps | tee -a results/convergence.jsonl
    steps=$((steps * 4))
done