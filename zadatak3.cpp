/*                                                                                                                                                                                                /*
Generirati proizvoljnu matricu. Distribuirati pojedni redak
pojedinom računalu(procesu). Formirati donju trokutastu matricu
sa ispisom naziva računala(procesa) koji je ispisao pojedini redak.
Program napisati korištenjem C++ funkcija.
*/
#include <algorithm>
#include <mpi.h>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Funkcija koja postavlja elemente iznad dijagonale na 0
vector<int> triangular_matrix(int rowIndex, vector<vector<int>>& matrix) {
    for (size_t i = rowIndex + 1; i < matrix[rowIndex].size(); i++) {
        matrix[rowIndex][i] = 0;
    }
    return matrix[rowIndex];
}

int main(int argc, char** argv) {
    MPI::Init(argc, argv);

    int rank = MPI::COMM_WORLD.Get_rank();
    int size = MPI::COMM_WORLD.Get_size();

    // Definicija matrice
    vector<vector<int>> matrix = {
        {1, 2, 3, 4},
        {4, 5, 6, 7},
        {9, 8, 7, 6},
        {5, 4, 7, 6}
    };

    int numRows = matrix.size();

    // Provjera da ima dovoljno procesa
    if (size < 2) {
        if (rank == 0) cout << "Potrebna su barem dva procesa (master + radnici)!\n";
        MPI::Finalize();
        return 0;
    }

    srand(time(nullptr) + rank); // random seed

    if (rank == 0) {
        // ----- MASTER -----
        vector<int> usedWorkers; // rankovi radnika kojima je vec dodijeljen red

        for (int row = 0; row < numRows; row++) {
            int dest;
            do {
                dest = 1 + rand() % (size - 1); // biramo radnika od 1 do size-1
            } while (find(usedWorkers.begin(), usedWorkers.end(), dest) != usedWorkers.end());

            usedWorkers.push_back(dest);

            // pošalji red radniku
            MPI::COMM_WORLD.Send(&row, 1, MPI::INT, dest, 0);
        }

        // Sada master prima obrađene redove
        for (int i = 0; i < numRows; i++) {
            MPI::Status status;
            int workerRow;
            char buffer[256]; // dovoljno velik za red
            MPI::COMM_WORLD.Recv(buffer, 256, MPI::CHAR, MPI::ANY_SOURCE, 0, status);
            workerRow = atoi(buffer); // prvi element u bufferu = index reda

            cout << "Proces 0 je primio obradjeni red: " << workerRow << " -> ";
            for (size_t j = 1; j < strlen(buffer); j++) {
                cout << (int)buffer[j] << "  ";
            }
            cout << endl;
        }

    } else {
        // ----- RADNIK -----
        int rowIndex;
        MPI::Status status;
        MPI::COMM_WORLD.Recv(&rowIndex, 1, MPI::INT, 0, 0, status);

        vector<int> processedRow = triangular_matrix(rowIndex, matrix);

        // Pošalji rezultat nazad ranku 0
        // Slanje redom: prvi element = index, ostatak = vrijednosti
        char sendBuffer[256];
        sendBuffer[0] = rowIndex; // prvi char = index
        for (size_t i = 0; i < processedRow.size(); i++) {
            sendBuffer[i + 1] = processedRow[i];
        }
        MPI::COMM_WORLD.Send(sendBuffer, processedRow.size() + 1, MPI::CHAR, 0, 0);
    }

    MPI::Finalize();
    return 0;
}
