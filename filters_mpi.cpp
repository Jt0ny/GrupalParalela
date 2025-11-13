#include "filters_mpi.h"
#include <mpi.h>
#include <cstring>
#include <algorithm>
#include <vector>

void aplicar_filtro_mpi(unsigned char* input, unsigned char* output, int width, int height, int tipo) {
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int delta = height / size;
    int extra = height % size;
    int local_height = delta + (rank < extra ? 1 : 0);
    int start_row = rank * delta + std::min(rank, extra);

    int buffer_size = width * local_height * 4;
    std::vector<unsigned char> local_input((local_height + 2) * width * 4);
    std::vector<unsigned char> local_output(local_height * width * 4);

    if (rank == 0) {
        for (int i = 0; i < size; ++i) {
            int h = delta + (i < extra ? 1 : 0);
            int start = i * delta + std::min(i, extra);
            int offset = (start - 1) * width * 4;
            int size_send = (h + 2) * width * 4;
            if (i == 0) offset = 0;
            if (i == 0) size_send -= width * 4;
            if (i == size - 1) size_send -= width * 4;

            if (i == 0) {
                std::memcpy(local_input.data(), input, size_send);
            } else {
                MPI_Send(input + offset, size_send, MPI_UNSIGNED_CHAR, i, 0, MPI_COMM_WORLD);
            }
        }
    } else {
        MPI_Status status;
        MPI_Recv(local_input.data(), (local_height + 2) * width * 4, MPI_UNSIGNED_CHAR, 0, 0, MPI_COMM_WORLD, &status);
    }

    // Reutilizamos función serial por simplicidad
    extern void aplicar_filtro_serial(unsigned char* input, unsigned char* output, int width, int height, int tipo);
    aplicar_filtro_serial(local_input.data() + width * 4, local_output.data(), width, local_height + 2, tipo);

    if (rank == 0) {
        std::memcpy(output, local_output.data(), buffer_size);
        for (int i = 1; i < size; ++i) {
            int h = delta + (i < extra ? 1 : 0);
            int offset = (i * delta + std::min(i, extra)) * width * 4;
            MPI_Status status;
            MPI_Recv(output + offset, h * width * 4, MPI_UNSIGNED_CHAR, i, 0, MPI_COMM_WORLD, &status);
        }
    } else {
        MPI_Send(local_output.data(), buffer_size, MPI_UNSIGNED_CHAR, 0, 0, MPI_COMM_WORLD);
    }
}
