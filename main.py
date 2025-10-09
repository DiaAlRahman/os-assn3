#!/usr/bin/env python3
import subprocess
import csv
import re

output_csv = "mergesort_results.csv"
num_elements = 100_000_000
seed = 1234

# run make clean and make all
print("Running make clean...")
subprocess.run(["make", "clean"], check=True)
print("Running make all...")
subprocess.run(["make", "all"], check=True)

results = []

for level in range(9):
    print(f"\nRunning level {level}...")
    proc = subprocess.run(
        ["./test-mergesort", str(num_elements), str(level), str(seed)],
        capture_output=True,
        text=True,   # ensures output is str
    )

    # merge stdout and stderr in case the program prints to stderr
    full_output = (proc.stdout + proc.stderr).strip()
    print(full_output)

    # regex to find "took XX.XX seconds"
    match = re.search(r"took ([0-9.]+) seconds", full_output)
    time_taken = float(match.group(1)) if match else None

    results.append({"level": level, "time_seconds": time_taken})

# write results to CSV
with open(output_csv, "w", newline="") as f:
    writer = csv.DictWriter(f, fieldnames=["level", "time_seconds"])
    writer.writeheader()
    writer.writerows(results)

print(f"\nResults saved to {output_csv}")
