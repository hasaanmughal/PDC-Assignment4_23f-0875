import csv
import os
import sys


PROJECT_ROOT = os.path.dirname(os.path.abspath(__file__))


def require_file(relative_path):
    path = os.path.join(PROJECT_ROOT, relative_path)
    if not os.path.isfile(path):
        print("FAIL: missing {0}".format(relative_path))
        return False
    return True


def main():
    required_files = [
        "Q1_Ring_Communication/1A_message_chain.c",
        "Q1_Ring_Communication/1B_ring_communication.c",
        "Q2_Collective_Operations/2A_mpi_broadcast.c",
        "Q2_Collective_Operations/2B_mpi_reduce.c",
        "Q3_Performance_Analyzer/src/performance_analyzer.py",
        "Q3_Performance_Analyzer/results/performance_results.csv",
    ]

    all_present = True
    for relative_path in required_files:
        all_present = require_file(relative_path) and all_present

    csv_path = os.path.join(
        PROJECT_ROOT,
        "Q3_Performance_Analyzer/results/performance_results.csv",
    )

    if os.path.isfile(csv_path):
        with open(csv_path, newline="", encoding="utf-8") as csv_file:
            rows = list(csv.DictReader(csv_file))
        if len(rows) != 9:
            print("FAIL: expected 9 performance measurements")
            all_present = False
        else:
            print("PASS: found 9 performance measurement rows")

    if all_present:
        print("PASS: required assignment files are present")
        return 0

    print("FAIL: one or more assignment checks failed")
    return 1


if __name__ == "__main__":
    sys.exit(main())
