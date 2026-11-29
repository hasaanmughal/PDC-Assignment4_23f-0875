import argparse
import csv
import os
import platform
import time
from multiprocessing import Pool, cpu_count

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np


def multiply_row_block(arguments):
    matrix_a_block, matrix_b = arguments
    return np.dot(matrix_a_block, matrix_b)


def serial_matrix_multiply(matrix_a, matrix_b):
    return np.dot(matrix_a, matrix_b)


def parallel_matrix_multiply(matrix_a, matrix_b, process_count):
    row_count = matrix_a.shape[0]
    block_size = max(1, (row_count + process_count - 1) // process_count)
    row_blocks = []

    for start in range(0, row_count, block_size):
        end = min(start + block_size, row_count)
        row_blocks.append((matrix_a[start:end, :], matrix_b))

    with Pool(processes=process_count) as pool:
        result_blocks = pool.map(multiply_row_block, row_blocks)

    return np.vstack(result_blocks)


def measure(matrix_size, process_count, repetitions):
    random_generator = np.random.default_rng(42)
    matrix_a = random_generator.random((matrix_size, matrix_size), dtype=np.float64)
    matrix_b = random_generator.random((matrix_size, matrix_size), dtype=np.float64)

    serial_times = []
    for _ in range(repetitions):
        start_time = time.perf_counter()
        serial_result = serial_matrix_multiply(matrix_a, matrix_b)
        serial_times.append(time.perf_counter() - start_time)

    serial_time = min(serial_times)
    parallel_time = 0.0
    parallel_result = None

    if process_count == 1:
        parallel_time = serial_time
        parallel_result = serial_result
    else:
        parallel_times = []
        for _ in range(repetitions):
            start_time = time.perf_counter()
            parallel_result = parallel_matrix_multiply(
                matrix_a, matrix_b, process_count
            )
            parallel_times.append(time.perf_counter() - start_time)
        parallel_time = min(parallel_times)

    if not np.allclose(serial_result, parallel_result, rtol=1e-9, atol=1e-9):
        raise RuntimeError("Serial and parallel matrix results do not match")

    speedup = serial_time / parallel_time
    efficiency = speedup / process_count
    return serial_time, parallel_time, speedup, efficiency


def save_csv(results, csv_path):
    field_names = [
        "matrix_size",
        "process_count",
        "serial_time_seconds",
        "parallel_time_seconds",
        "speedup",
        "efficiency",
    ]

    with open(csv_path, "w", newline="", encoding="utf-8") as csv_file:
        writer = csv.DictWriter(csv_file, fieldnames=field_names)
        writer.writeheader()
        writer.writerows(results)


def plot_results(results, figures_directory):
    os.makedirs(figures_directory, exist_ok=True)
    matrix_sizes = sorted(set(row["matrix_size"] for row in results))

    for matrix_size in matrix_sizes:
        size_rows = [
            row for row in results if row["matrix_size"] == matrix_size
        ]
        process_counts = [row["process_count"] for row in size_rows]
        parallel_times = [
            row["parallel_time_seconds"] for row in size_rows
        ]
        speedups = [row["speedup"] for row in size_rows]
        efficiencies = [row["efficiency"] for row in size_rows]

        plt.figure(figsize=(8, 5))
        plt.plot(
            process_counts,
            parallel_times,
            marker="o",
            linewidth=2,
            label="Measured",
        )
        plt.xlabel("Number of Processes")
        plt.ylabel("Parallel Execution Time (seconds)")
        plt.title("Execution Time vs Process Count ({0}x{0})".format(matrix_size))
        plt.grid(True, linestyle="--", alpha=0.6)
        plt.legend()
        plt.tight_layout()
        plt.savefig(
            os.path.join(
                figures_directory,
                "execution_time_{0}.png".format(matrix_size),
            )
        )
        plt.close()

        plt.figure(figsize=(8, 5))
        plt.plot(
            process_counts,
            speedups,
            marker="o",
            linewidth=2,
            label="Measured Speedup",
        )
        plt.plot(
            process_counts,
            process_counts,
            linestyle="--",
            linewidth=2,
            label="Ideal Speedup",
        )
        plt.xlabel("Number of Processes")
        plt.ylabel("Speedup")
        plt.title("Speedup vs Process Count ({0}x{0})".format(matrix_size))
        plt.grid(True, linestyle="--", alpha=0.6)
        plt.legend()
        plt.tight_layout()
        plt.savefig(
            os.path.join(
                figures_directory,
                "speedup_{0}.png".format(matrix_size),
            )
        )
        plt.close()

        plt.figure(figsize=(8, 5))
        plt.plot(
            process_counts,
            efficiencies,
            marker="o",
            linewidth=2,
            color="green",
        )
        plt.axhline(1.0, linestyle="--", linewidth=2, color="gray")
        plt.xlabel("Number of Processes")
        plt.ylabel("Efficiency")
        plt.title("Parallel Efficiency ({0}x{0})".format(matrix_size))
        plt.grid(True, linestyle="--", alpha=0.6)
        plt.tight_layout()
        plt.savefig(
            os.path.join(
                figures_directory,
                "efficiency_{0}.png".format(matrix_size),
            )
        )
        plt.close()


def save_machine_info(info_path):
    machine_info = (
        "Python: {0}\n"
        "Platform: {1}\n"
        "Available logical CPU count: {2}\n"
        "NumPy: {3}\n"
    ).format(
        platform.python_version(),
        platform.platform(),
        cpu_count(),
        np.__version__,
    )

    with open(info_path, "w", encoding="utf-8") as info_file:
        info_file.write(machine_info)


def parse_arguments():
    parser = argparse.ArgumentParser(
        description="Compare serial and multiprocessing matrix multiplication"
    )
    parser.add_argument(
        "--sizes",
        default="100,200,400",
        help="Comma-separated square matrix sizes",
    )
    parser.add_argument(
        "--processes",
        default="1,2,4",
        help="Comma-separated process counts",
    )
    parser.add_argument(
        "--repetitions",
        type=int,
        default=3,
        help="Number of timing repetitions; fastest result is stored",
    )
    return parser.parse_args()


def main():
    arguments = parse_arguments()
    matrix_sizes = [int(value) for value in arguments.sizes.split(",")]
    process_counts = [int(value) for value in arguments.processes.split(",")]

    if arguments.repetitions < 1:
        raise ValueError("Repetitions must be at least 1")

    for process_count in process_counts:
        if process_count < 1:
            raise ValueError("Process counts must be positive")

    project_directory = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    results_directory = os.path.join(project_directory, "results")
    figures_directory = os.path.join(project_directory, "figures")
    os.makedirs(results_directory, exist_ok=True)

    results = []
    for matrix_size in matrix_sizes:
        for process_count in process_counts:
            serial_time, parallel_time, speedup, efficiency = measure(
                matrix_size, process_count, arguments.repetitions
            )
            results.append(
                {
                    "matrix_size": matrix_size,
                    "process_count": process_count,
                    "serial_time_seconds": serial_time,
                    "parallel_time_seconds": parallel_time,
                    "speedup": speedup,
                    "efficiency": efficiency,
                }
            )
            print(
                "Matrix {0}x{0}, processes={1}: "
                "serial={2:.6f}s, parallel={3:.6f}s, "
                "speedup={4:.3f}, efficiency={5:.3f}".format(
                    matrix_size,
                    process_count,
                    serial_time,
                    parallel_time,
                    speedup,
                    efficiency,
                )
            )

    csv_path = os.path.join(results_directory, "performance_results.csv")
    info_path = os.path.join(results_directory, "machine_info.txt")
    save_csv(results, csv_path)
    save_machine_info(info_path)
    plot_results(results, figures_directory)

    print("Saved CSV: {0}".format(csv_path))
    print("Saved machine information: {0}".format(info_path))
    print("Saved plots in: {0}".format(figures_directory))


if __name__ == "__main__":
    main()
