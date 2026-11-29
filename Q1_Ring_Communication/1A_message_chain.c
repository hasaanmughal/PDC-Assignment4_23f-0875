#include <stdio.h>
#include <stdlib.h>

#include <mpi.h>

int main(int argc, char *argv[])
{
    int mpi_error;
    int process_count;
    int rank;
    int value;

    /* MPI_Init starts the MPI runtime and creates the execution environment. */
    mpi_error = MPI_Init(&argc, &argv);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Init failed.\n");
        return EXIT_FAILURE;
    }

    /* MPI_Comm_size obtains the total number of processes in MPI_COMM_WORLD. */
    mpi_error = MPI_Comm_size(MPI_COMM_WORLD, &process_count);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Comm_size failed.\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    if (process_count != 4)
    {
        fprintf(stderr,
                "Error: 1A_message_chain requires exactly 4 processes; received %d.\n",
                process_count);

        /* MPI_Abort terminates all MPI processes when the process count is invalid. */
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    /* MPI_Comm_rank identifies each process by its rank from 0 to 3. */
    mpi_error = MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Comm_rank failed.\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    if (rank == 0)
    {
        value = 42;

        /* MPI_Send sends the initial value to process 1 using tag 0. */
        mpi_error = MPI_Send(&value, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        if (mpi_error != MPI_SUCCESS)
        {
            fprintf(stderr, "Process 0: MPI_Send failed.\n");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
            return EXIT_FAILURE;
        }

        printf("Process 0: sent %d to Process 1\n", value);
        fflush(stdout);
    }
    else if (rank == 1)
    {
        /* MPI_Recv receives 42 from process 0 using the matching tag 0. */
        mpi_error = MPI_Recv(&value, 1, MPI_INT, 0, 0, MPI_COMM_WORLD,
                             MPI_STATUS_IGNORE);
        if (mpi_error != MPI_SUCCESS)
        {
            fprintf(stderr, "Process 1: MPI_Recv failed.\n");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
            return EXIT_FAILURE;
        }

        printf("Process 1: received %d\n", value);
        value = value * 2;

        /* MPI_Send forwards the multiplied value 84 to process 2 using tag 1. */
        mpi_error = MPI_Send(&value, 1, MPI_INT, 2, 1, MPI_COMM_WORLD);
        if (mpi_error != MPI_SUCCESS)
        {
            fprintf(stderr, "Process 1: MPI_Send failed.\n");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
            return EXIT_FAILURE;
        }

        printf("Process 1: sent %d to Process 2\n", value);
        fflush(stdout);
    }
    else if (rank == 2)
    {
        /* MPI_Recv receives 84 from process 1 using the matching tag 1. */
        mpi_error = MPI_Recv(&value, 1, MPI_INT, 1, 1, MPI_COMM_WORLD,
                             MPI_STATUS_IGNORE);
        if (mpi_error != MPI_SUCCESS)
        {
            fprintf(stderr, "Process 2: MPI_Recv failed.\n");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
            return EXIT_FAILURE;
        }

        printf("Process 2: received %d\n", value);
        value = value + 10;

        /* MPI_Send forwards the incremented value 94 to process 3 using tag 2. */
        mpi_error = MPI_Send(&value, 1, MPI_INT, 3, 2, MPI_COMM_WORLD);
        if (mpi_error != MPI_SUCCESS)
        {
            fprintf(stderr, "Process 2: MPI_Send failed.\n");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
            return EXIT_FAILURE;
        }

        printf("Process 2: sent %d to Process 3\n", value);
        fflush(stdout);
    }
    else
    {
        /* MPI_Recv receives the final value 94 from process 2 using tag 2. */
        mpi_error = MPI_Recv(&value, 1, MPI_INT, 2, 2, MPI_COMM_WORLD,
                             MPI_STATUS_IGNORE);
        if (mpi_error != MPI_SUCCESS)
        {
            fprintf(stderr, "Process 3: MPI_Recv failed.\n");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
            return EXIT_FAILURE;
        }

        printf("Process 3: final value = %d\n", value);
        fflush(stdout);
    }

    /* MPI_Finalize releases MPI resources after all communication is complete. */
    mpi_error = MPI_Finalize();
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Finalize failed.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
