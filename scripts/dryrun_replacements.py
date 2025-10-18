#!/usr/bin/env python3
import csv
import subprocess
import sys
from pathlib import Path

if len(sys.argv) < 2:
    print("Usage: dryrun_replacements.py <csv-file>")
    sys.exit(2)

csv_path = Path(sys.argv[1])
if not csv_path.exists():
    print(f"CSV file not found: {csv_path}")
    sys.exit(2)

rules = []
with csv_path.open(newline='') as f:
    reader = csv.reader(f)
    header = next(reader, None)
    for row in reader:
        if not row: 
            continue
        old = row[0].strip()
        new = row[1].strip() if len(row) > 1 else ''
        if old == 'Old':
            # skip header-like rows
            continue
        if old == '':
            continue
        rules.append((old, new))

print(f"Loaded {len(rules)} replacement rules from {csv_path}\n")

total_matches = 0
patterns_with_matches = 0

for i, (old, new) in enumerate(rules, start=1):
    # run git grep for tracked files, literal, case-sensitive
    try:
        res = subprocess.run(['git', 'grep', '-n', '-F', '--', old], capture_output=True, text=True)
    except Exception as e:
        print(f"Error running git grep for pattern {old}: {e}")
        continue

    out = res.stdout.strip()
    lines = out.splitlines() if out else []
    count = len(lines)
    if count > 0:
        patterns_with_matches += 1
        total_matches += count
        print(f"{i:03d}. {old} -> {new}: {count} match(es)")
        for sample in lines[:5]:
            print(f"    {sample}")
        if count > 5:
            print(f"    ...and {count-5} more matches")
        print()

print(f"Dry-run complete. Patterns with >=1 match: {patterns_with_matches}. Total matches: {total_matches}.")
print("No files were modified. To apply, confirm and I will create a new branch and make replacements.")
