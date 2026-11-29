# PDC Assignment 4

This repository contains the MPI communication exercises and Python
multiprocessing performance analyzer.

## Requirements

- Ubuntu/Linux
- GCC
- Open MPI
- Python 3
- NumPy
- Matplotlib

Install the Python packages on Ubuntu with:

```bash
sudo apt-get update
sudo apt-get install -y python3-numpy python3-matplotlib
```

## 1A - Message Chain

```bash
cd ~/f230875-pdc_A4
mpicc -Wall -Wextra -pedantic -o Q1_Ring_Communication/1A_message_chain \
  Q1_Ring_Communication/1A_message_chain.c
mpirun --oversubscribe -np 4 Q1_Ring_Communication/1A_message_chain
```

## 1B - Ring Communication

```bash
cd ~/f230875-pdc_A4
mpicc -Wall -Wextra -pedantic -o Q1_Ring_Communication/1B_ring_communication \
  Q1_Ring_Communication/1B_ring_communication.c
mpirun --oversubscribe -np 1 Q1_Ring_Communication/1B_ring_communication
mpirun --oversubscribe -np 3 Q1_Ring_Communication/1B_ring_communication
mpirun --oversubscribe -np 4 Q1_Ring_Communication/1B_ring_communication
```

## 2A - MPI Broadcast

```bash
cd ~/f230875-pdc_A4
mpicc -Wall -Wextra -pedantic -o Q2_Collective_Operations/2A_mpi_broadcast \
  Q2_Collective_Operations/2A_mpi_broadcast.c
mpirun --oversubscribe -np 2 Q2_Collective_Operations/2A_mpi_broadcast
mpirun --oversubscribe -np 4 Q2_Collective_Operations/2A_mpi_broadcast
```

## 2B - MPI Reduction

```bash
cd ~/f230875-pdc_A4
mpicc -Wall -Wextra -pedantic -o Q2_Collective_Operations/2B_mpi_reduce \
  Q2_Collective_Operations/2B_mpi_reduce.c
mpirun --oversubscribe -np 2 Q2_Collective_Operations/2B_mpi_reduce
mpirun --oversubscribe -np 4 Q2_Collective_Operations/2B_mpi_reduce
```

## 3 - Performance Analyzer

```bash
cd ~/f230875-pdc_A4
python3 Q3_Performance_Analyzer/src/performance_analyzer.py \
  --sizes 100,200,400 --processes 1,2,4 --repetitions 3
```

The analyzer writes actual measurements to
`Q3_Performance_Analyzer/results/performance_results.csv`, machine details to
`Q3_Performance_Analyzer/results/machine_info.txt`, and PNG plots to
`Q3_Performance_Analyzer/figures/`.

## Run All MPI Tests

```bash
cd ~/f230875-pdc_A4
./run_mpi_tests.sh
```

To validate the repository layout and performance results:

```bash
python3 test_assignment.py
```
