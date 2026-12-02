import argparse
from collections import Counter
import csv
from pathlib import Path
import sys

parser = argparse.ArgumentParser()
parser.add_argument("capture", type=Path)
parser.add_argument("--block", type=int)
args = parser.parse_args()

blocks = {}
with args.capture.open(encoding="utf-8-sig") as capture:
    for marker, block, index, value in (
        row for row in csv.reader(capture) if len(row) == 4 and row[0] == "# raw"
    ):
        blocks.setdefault(int(block), {})[int(index)] = int(value)

if not blocks:
    parser.error("capture contains no raw blocks")
selected = args.block if args.block is not None else max(blocks)
samples = blocks.get(selected, {})
if set(samples) != set(range(1024)):
    parser.error(f"block {selected} is missing samples")
if any(not 0 <= value <= 4095 for value in samples.values()):
    parser.error(f"block {selected} contains an invalid ADC count")

writer = csv.writer(sys.stdout, lineterminator="\n")
writer.writerow(("adc_count", "frequency"))
writer.writerows(sorted(Counter(samples.values()).items()))

