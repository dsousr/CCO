#include <iostream>
#include <mpi.h>

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 2) {
        if (rank == 0) {
            std::cerr << "Erro: Este exercicio deve ser executado com exatamente 2 processos." << std::endl;
        }
        MPI_Finalize();
        return 1;
    }

    const int NUM_TROCAS = 10;
    int contador = 0;

    if (rank == 0) {
        for (int i = 0; i < NUM_TROCAS; i++) {
            if (i % 2 == 0) {
                MPI_Send(&contador, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
            } else {
                MPI_Recv(&contador, 1, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                contador++;
                if (i < NUM_TROCAS - 1)
                    std::cout << "Processo 0 recebeu " << contador - 1 << ", enviando " << contador << "." << std::endl;
            }
        }
        std::cout << "Processo 0 recebeu " << contador - 1 << ", finalizando." << std::endl;

    } else if (rank == 1) {
        for (int i = 0; i < NUM_TROCAS; i++) {
            if (i % 2 == 0) {
                MPI_Recv(&contador, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                contador++;
                std::cout << "Processo 1 recebeu " << contador - 1 << ", enviando " << contador << "." << std::endl;
                MPI_Send(&contador, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
            }
        }
    }

    MPI_Finalize();
    return 0;
}