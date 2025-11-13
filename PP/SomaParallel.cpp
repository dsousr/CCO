#include <iostream>
#include <vector>
#include <numeric>
#include <mpi.h>

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 2) {
        if (rank == 0) std::cerr << "Erro: Requer pelo menos 2 processos." << std::endl;
        MPI_Finalize();
        return 1;
    }

    const int TAMANHO_TOTAL = 1200;

    if (rank == 0) {
        if (TAMANHO_TOTAL % (size - 1) != 0) {
            std::cerr << "O tamanho do vetor nao e divisivel pelo numero de trabalhadores." << std::endl;
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        std::vector<int> vetor_mestre(TAMANHO_TOTAL, 1);
        int tamanho_parte = TAMANHO_TOTAL / (size - 1);

        std::cout << "Mestre (P0): Dividindo o trabalho para " << (size - 1) << " trabalhadores." << std::endl;

        for (int i = 1; i < size; i++) {
            MPI_Send(&vetor_mestre[(i - 1) * tamanho_parte], tamanho_parte, MPI_INT, i, 0, MPI_COMM_WORLD);
        }

        int soma_total = 0, soma_parcial = 0;
        for (int i = 1; i < size; i++) {
            MPI_Recv(&soma_parcial, 1, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            soma_total += soma_parcial;
        }

        std::cout << "Mestre (P0): Recebi todas as somas parciais." << std::endl;
        std::cout << "Mestre (P0): A SOMA TOTAL E: " << soma_total << "." << std::endl;

    } else {
        int tamanho_parte = TAMANHO_TOTAL / (size - 1);
        std::vector<int> parte(tamanho_parte);

        MPI_Recv(parte.data(), tamanho_parte, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        int soma_parcial = std::accumulate(parte.begin(), parte.end(), 0);
        std::cout << "Trabalhador (P" << rank << "): Recebi minha parte, minha soma parcial é " << soma_parcial << "." << std::endl;

        MPI_Send(&soma_parcial, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}