#include <stdio.h>
#include <stdlib.h>

#include <mpi.h>

int main(int argc, char *argv[])
{
    int mpi_error;
    int process_count;
    int rank;
    int ring_sum;

    /* MPI_Init starts the MPI runtime and creates the execution environment. */
    mpi_error = MPI_Init(&argc, &argv);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Init failed.\n");
        return EXIT_FAILURE;
    }

    /* MPI_Comm_size obtains the number of processes in MPI_COMM_WORLD. */
    mpi_error = MPI_Comm_size(MPI_COMM_WORLD, &process_count);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Comm_size failed.\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    /* MPI_Comm_rank obtains the rank of this process in the ring. */
    mpi_error = MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Comm_rank failed.\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    if (rank == 0)
    {
        ring_sum = rank;

        if (process_count == 1)
        {
            printf("Process 0: ring sum = %d\n", ring_sum);
        }
        else
        {
            int receiver = 1;

            /* Send the initial ring value clockwise to process 1. */
            mpi_error = MPI_Send(&ring_sum, 1, MPI_INT, receiver, 0,
                                 MPI_COMM_WORLD);
            if (mpi_error != MPI_SUCCESS)
            {
                fprintf(stderr, "Process 0: MPI_Send failed.\n");
                MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
                return EXIT_FAILURE;
            }
            printf("Process 0: sent %d to Process 1\n", ring_sum);
            fflush(stdout);

            /* Receive the completed sum from the last process in the ring. */
            mpi_error = MPI_Recv(&ring_sum, 1, MPI_INT, process_count - 1, 0,
                                 MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            if (mpi_error != MPI_SUCCESS)
            {
                fprintf(stderr, "Process 0: MPI_Recv failed.\n");
                MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
                return EXIT_FAILURE;
            }

            printf("Process 0: ring sum = %d\n", ring_sum);
            fflush(stdout);
        }
    }
    else
    {
        int sender = rank - 1;

        /* Receive the current sum from the previous process in the ring. */
        mpi_error = MPI_Recv(&ring_sum, 1, MPI_INT, sender, 0, MPI_COMM_WORLD,
                             MPI_STATUS_IGNORE);
        if (mpi_error != MPI_SUCCESS)
        {
            fprintf(stderr, "Process %d: MPI_Recv failed.\n", rank);
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
            return EXIT_FAILURE;
        }

        printf("Process %d: received %d\n", rank, ring_sum);
        ring_sum += rank;

        if (rank == process_count - 1)
        {
            /* Send the completed sum around the ring back to process 0. */
            mpi_error = MPI_Send(&ring_sum, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
            if (mpi_error != MPI_SUCCESS)
            {
                fprintf(stderr, "Process %d: MPI_Send failed.\n", rank);
                MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
                return EXIT_FAILURE;
            }

            printf("Process %d: sent ring sum %d back to Process 0\n",
                   rank, ring_sum);
        }
        else
        {
            int receiver = rank + 1;

            /* Forward the updated sum clockwise to the next process. */
            mpi_error = MPI_Send(&ring_sum, 1, MPI_INT, receiver, 0,
                                 MPI_COMM_WORLD);
            if (mpi_error != MPI_SUCCESS)
            {
                fprintf(stderr, "Process %d: MPI_Send failed.\n", rank);
                MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
                return EXIT_FAILURE;
            }

            printf("Process %d: sent %d to Process %d\n",
                   rank, ring_sum, receiver);
        }
        fflush(stdout);
    }

    /* MPI_Finalize releases MPI resources after the ring communication ends. */
    mpi_error = MPI_Finalize();
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Finalize failed.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
