import json
import math
import matplotlib.pyplot as plt

h_values = []
errors = []

with open("results/convergence.jsonl") as file:
    for line in file:
        run = json.loads(line)
        h_values.append(1 / (run["n"] + 1))
        errors.append(run["linf"])

slope = math.log(errors[0] / errors[-1]) / math.log(h_values[0] / h_values[-1])
print("slope:", slope)

plt.loglog(h_values, errors, "o-")
plt.xlabel("h (grid spacing)")
plt.ylabel("biggest error (linf)")
plt.title(f"Convergence: slope = {slope:.2f}")
plt.minorticks_off()
plt.xticks(h_values, ["1/16", "1/32", "1/64", "1/128", "1/256"])
plt.savefig("results/convergence.png")