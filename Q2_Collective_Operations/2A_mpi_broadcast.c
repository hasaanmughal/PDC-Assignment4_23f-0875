#include <stdio.h>
#include <stdlib.h>

#include <mpi.h>

int main(int argc, char *argv[])
{
    int mpi_error;
    int process_count;
    int rank;
    int broadcast_value;

    /* MPI_Init starts the MPI runtime and creates the execution environment. */
    mpi_error = MPI_Init(&argc, &argv);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Init failed.\n");
        return EXIT_FAILURE;
    }

    /* MPI_Comm_size gets the total number of processes in MPI_COMM_WORLD. */
    mpi_error = MPI_Comm_size(MPI_COMM_WORLD, &process_count);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Comm_size failed.\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    /* MPI_Comm_rank identifies this process with a rank in MPI_COMM_WORLD. */
    mpi_error = MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Comm_rank failed.\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    if (rank == 0)
    {
        broadcast_value = 100;
        printf("Process 0: broadcasting value %d to %d processes\n",
               broadcast_value, process_count);
        fflush(stdout);
    }

    /*
     * MPI_Bcast sends the value from rank 0 to every process.
     * All ranks call it with the same datatype, count, root, and communicator.
     */
    mpi_error = MPI_Bcast(&broadcast_value, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "Process %d: MPI_Bcast failed.\n", rank);
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    printf("Process %d: received broadcast value %d\n",
           rank, broadcast_value);
    fflush(stdout);

    /* MPI_Finalize releases MPI resources after collective communication ends. */
    mpi_error = MPI_Finalize();
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Finalize failed.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
