/*Implementirati paralelni program u C++ jeziku koristeći 
MPI biblioteku koji čita niz cijelih brojeva iz tekstualne
 datoteke podaci.txt. Nakon učitavanja podataka, program mora
 sinkronizirati sve procese te raspodijeliti elemente niza među procesima na kružni način.
 Svaki proces ispisuje koje je vrijednosti obradio.*/
#include <iostream>
#include <fstream>
#include <vector>
#include <mpi.h>

using namespace std;

int main(int argc, char* argv[])
{
    int rank, size, num;
    MPI::Init(argc, argv);
    rank = MPI::COMM_WORLD.Get_rank();
    size = MPI::COMM_WORLD.Get_size();

    vector<int> data;
    ifstream file("podaci.txt");

    while (file >> num)
    {
        data.push_back(num);
    }
    file.close();

    MPI::COMM_WORLD.Barrier();

    for (int i = rank; i < data.size(); i += size)
    {
        cout << "Proces " << rank << " je procitao: " << data[i] << endl;
    }

    MPI::Finalize();
    return 0;
}
