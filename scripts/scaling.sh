mkdir -p results
rm -f results/scaling.jsonl

for threads in 1 2 4 8
do
    for trial in 1 2 3
    do
        OMP_NUM_THREADS=$threads ./bin/heat --n 2048 --steps 100 | tee -a results/scaling.jsonl
    done
done