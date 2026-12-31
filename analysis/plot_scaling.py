import json
import statistics
import matplotlib.pyplot as plt

times = {}

with open("results/scaling.jsonl") as file:
    for line in file:
        run = json.loads(line)
        p = run["threads"]
        if p not in times:
            times[p] = []
        times[p].append(run["seconds"])

threads = sorted(times)
one_thread = statistics.median(times[1])
speedups = []

for p in threads:
    speedup = one_thread / statistics.median(times[p])
    speedups.append(speedup)
    print(p, "threads: speedup", round(speedup, 2), "efficiency", round(speedup / p, 2))

plt.plot(threads, speedups, "o-", label="measured")
plt.plot(threads, threads, "--", label="ideal")
plt.xlabel("threads")
plt.ylabel("speedup")
plt.title("Speedup, n = 2048")
plt.xticks(threads)
plt.legend()
plt.savefig("results/speedup.png")