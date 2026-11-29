#include <stdio.h>
#include <stdlib.h>

#include <mpi.h>

int main(int argc, char *argv[])
{
    int mpi_error;
    int process_count;
    int rank;
    int local_value;
    int reduced_sum;

    /* MPI_Init starts the MPI runtime and creates the execution environment. */
    mpi_error = MPI_Init(&argc, &argv);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Init failed.\n");
        return EXIT_FAILURE;
    }

    /* MPI_Comm_size gets the number of processes in MPI_COMM_WORLD. */
    mpi_error = MPI_Comm_size(MPI_COMM_WORLD, &process_count);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Comm_size failed.\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    /* MPI_Comm_rank identifies this process by rank in MPI_COMM_WORLD. */
    mpi_error = MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Comm_rank failed.\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    local_value = rank + 1;
    reduced_sum = 0;

    /*
     * MPI_Reduce adds one local value from every rank using MPI_SUM.
     * Only the root process stores the combined result in reduced_sum.
     */
    mpi_error = MPI_Reduce(&local_value, &reduced_sum, 1, MPI_INT,
                           MPI_SUM, 0, MPI_COMM_WORLD);
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "Process %d: MPI_Reduce failed.\n", rank);
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        return EXIT_FAILURE;
    }

    if (rank == 0)
    {
        printf("Process 0: reduced sum = %d from %d processes\n",
               reduced_sum, process_count);
    }
    else
    {
        printf("Process %d: contributed %d\n", rank, local_value);
    }
    fflush(stdout);

    /* MPI_Finalize releases MPI resources after the reduction is complete. */
    mpi_error = MPI_Finalize();
    if (mpi_error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI_Finalize failed.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
