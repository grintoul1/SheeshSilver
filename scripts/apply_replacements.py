#!/usr/bin/env python3
import csv
import subprocess
import sys
from pathlib import Path

if len(sys.argv) < 2:
    print("Usage: apply_replacements.py <csv-file>")
    sys.exit(2)

csv_path = Path(sys.argv[1])
if not csv_path.exists():
    print(f"CSV file not found: {csv_path}")
    sys.exit(2)

# Load rules
rules = []
with csv_path.open(newline='') as f:
    reader = csv.reader(f)
    next(reader, None)
    for row in reader:
        if not row:
            continue
        old = row[0].strip()
        new = row[1].strip() if len(row) > 1 else ''
        if old == '':
            continue
        rules.append((old, new))

if not rules:
    print("No rules found. Exiting.")
    sys.exit(0)

# Get tracked files
res = subprocess.run(['git', 'ls-files'], capture_output=True, text=True)
if res.returncode != 0:
    print("Failed to get tracked files")
    print(res.stderr)
    sys.exit(1)

tracked = [p for p in res.stdout.splitlines()]
# Exclude the CSV itself and the helper scripts to avoid self-modifying them
excludes = {str(csv_path), 'scripts/dryrun_replacements.py', 'scripts/apply_replacements.py'}

files_to_process = [Path(p) for p in tracked if p not in excludes]

summary = {}
files_changed = []
for path in files_to_process:
    try:
        text = path.read_text(encoding='utf-8')
    except Exception:
        # skip binary or unreadable files
        continue
    original = text
    total_replacements = 0
    for old, new in rules:
        if old in text:
            count = text.count(old)
            if count:
                text = text.replace(old, new)
                total_replacements += count
    if total_replacements > 0 and text != original:
        path.write_text(text, encoding='utf-8')
        files_changed.append((str(path), total_replacements))

# Summarize
total_files = len(files_changed)
total_repl = sum(c for _, c in files_changed)
print(f"Applied replacements in {total_files} file(s); total replacements: {total_repl}")
for p, c in files_changed:
    print(f"  {p}: {c} replacement(s)")

# Exit with success
sys.exit(0)
