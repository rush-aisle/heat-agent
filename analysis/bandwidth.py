import json
import statistics

times = {}
with open("results/scaling.jsonl") as file:
    for line in file:
        run = json.loads(line)
        n = run["n"]
        steps = run["steps"]
        p = run["threads"]
        if p not in times:
            times[p] = []
        times[p].append(run["seconds"])

updates = n * n * steps          
BYTES_PER_UPDATE = 16            

print("threads  seconds  Gupdates/s  GB/s")
for p in sorted(times):
    secs = statistics.median(times[p])
    rate = updates / secs        # updates per second
    print(p, round(secs, 3), round(rate / 1e9, 2), round(rate * BYTES_PER_UPDATE / 1e9, 1))