CC = mpicc
CFLAGS = -Wall -Wextra -pedantic

.PHONY: all clean test

all:
	$(CC) $(CFLAGS) -o Q1_Ring_Communication/1A_message_chain Q1_Ring_Communication/1A_message_chain.c
	$(CC) $(CFLAGS) -o Q1_Ring_Communication/1B_ring_communication Q1_Ring_Communication/1B_ring_communication.c
	$(CC) $(CFLAGS) -o Q2_Collective_Operations/2A_mpi_broadcast Q2_Collective_Operations/2A_mpi_broadcast.c
	$(CC) $(CFLAGS) -o Q2_Collective_Operations/2B_mpi_reduce Q2_Collective_Operations/2B_mpi_reduce.c

test:
	mpirun --oversubscribe -np 4 Q1_Ring_Communication/1A_message_chain
	mpirun --oversubscribe -np 4 Q1_Ring_Communication/1B_ring_communication
	mpirun --oversubscribe -np 4 Q2_Collective_Operations/2A_mpi_broadcast
	mpirun --oversubscribe -np 4 Q2_Collective_Operations/2B_mpi_reduce

clean:
	rm -f Q1_Ring_Communication/1A_message_chain
	rm -f Q1_Ring_Communication/1B_ring_communication
	rm -f Q2_Collective_Operations/2A_mpi_broadcast
	rm -f Q2_Collective_Operations/2B_mpi_reduce
