mkdir -p results
rm -f results/stability.jsonl

for r in 0.20 0.25 0.26 0.30 0.40
do
    for steps in 100 1000 3000
    do
        ./bin/heat --n 32 --r $r --steps $steps | tee -a results/stability.jsonl
    done
done