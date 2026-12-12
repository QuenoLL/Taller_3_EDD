#include "BFS.hpp"
#include <queue>

/**
 * Busca el camino mas corto entre origen y destino
 */
Camino BFS::buscar(const Grafo& grafo, const Catalogo& catalogo, int origen, int destino) const {
    int n = grafo.numVertices();

    if(origen < 0 || origen >= n || destino < 0 || destino >= n) return Camino();

    
    vector<int> padre(n, -1);
    padre[origen] = origen;

    queue<int> cola;
    cola.push(origen);

    while(!cola.empty()){
        int u = cola.front();
        cola.pop();

        if(u == destino){
            break; // ya llegamos, no hace falta seguir
        }

        vector<int> vec = grafo.vecinos(u);
        for(size_t i = 0; i < vec.size(); i++){
            int v = vec[i];
            if(padre[v] == -1){ // aun no visitado
                padre[v] = u;
                cola.push(v);
            }
        }
    }

    return reconstruirCamino(padre, origen, destino, catalogo);// Reconstruye el camino de origen a destino
}
