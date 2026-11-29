#!/bin/bash

set -e

make all

mpirun --oversubscribe -np 4 Q1_Ring_Communication/1A_message_chain
mpirun --oversubscribe -np 1 Q1_Ring_Communication/1B_ring_communication
mpirun --oversubscribe -np 3 Q1_Ring_Communication/1B_ring_communication
mpirun --oversubscribe -np 4 Q1_Ring_Communication/1B_ring_communication
mpirun --oversubscribe -np 2 Q2_Collective_Operations/2A_mpi_broadcast
mpirun --oversubscribe -np 4 Q2_Collective_Operations/2A_mpi_broadcast
mpirun --oversubscribe -np 2 Q2_Collective_Operations/2B_mpi_reduce
mpirun --oversubscribe -np 4 Q2_Collective_Operations/2B_mpi_reduce
