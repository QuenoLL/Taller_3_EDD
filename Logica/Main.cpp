#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include "SistemaImpl.hpp"

using namespace std;

/**
 * Imprime el resultado de una busqueda
 */
void mostrarResultado(const string& algoritmo, const Camino& camino) {
    if(camino.getExiste()){
        cout << algoritmo << " (" << camino.getClics() << " clics): " << camino.toString() << endl;
    } else{
        cout << algoritmo << ": sin camino" << endl;
    }
}

/**
 * Permite seleccionar que grafoo construir
 * Si se pasa un argumento lo usa
 */

 string seleccionarModo(int argc, char*agv[]){
    if (argc >= 2){
        return string(argv[1]);
    }
    int opcion = 0;
    while (true){
        cout << "=== Seleccion de representacion del grafo === " << endl;
        cout << "1. Sin construir ningun grafo " << endl;
        cout << "2. Solo matriz de adyacencia   " << endl;
        cout << "3. Solo lista de adyacencia  " << endl;
        cout << "4. Solo lista de arcos " << endl;
        cout << "5. Todas las representaciones  " << endl;
        cout << "Seleccione una opcion (1..5):  " << endl;

        if (!(cin >> opcion)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout << "Entrada inválida. Intente nuevamente. \n" <<endl;
            continue;
        }
        switch(opcion){
            case 1: return "ninguno";   
            case 2: return "matriz";
            case 3: return "lista";
            case 4: return "arcos";
            case 5: return "todos";
            default:
            cout << "Opcion fuera de rango. Intente nuevamente. \n" << endl;
        }
    }
 }