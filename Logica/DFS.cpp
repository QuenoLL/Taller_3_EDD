#include "DFS.hpp"
#include <stack>
#include <utility>

/**
 * Busca el camino segun un origen y destino mediante DFS, osea por profundidad.
 */
Camino DFS::buscar(const Grafo& grafo, const Catalogo& catalogo, int origen, int destino)const {
    int n = grafo.numVertices();

    // Ids invalidos: no hay camino.
    if(origen < 0 || origen >= n || destino < 0 || destino >= n){
        return Camino();
    }

    // padre[v] = vertice desde el que se llego a v; -1 si no se ha visitado.
    vector<int> padre(n, -1);

    // Cada elemento de la pila es (vertice, desde donde se llego a el).
    // El padre definitivo se fija recien al sacarlo, cuando de verdad se visita.
    stack< pair<int,int> > pila;
    pila.push(make_pair(origen, origen));

    //Uso de la pila, mientas no este vacia
    while(!pila.empty()){
        int u = pila.top().first;
        int desde = pila.top().second;
        pila.pop();

        if(padre[u] != -1){
            continue; // ya fue visitado por otro camino
        }
        padre[u] = desde;

        if(u == destino){
            break; // ya llegamos, no hace falta seguir
        }

        vector<int> vec = grafo.vecinos(u);
        for(size_t i = 0; i < vec.size(); i++){
            int v = vec[i];
            if(padre[v] == -1){ // aun no visitado
                pila.push(make_pair(v, u));
            }
        }
    }

    return reconstruirCamino(padre, origen, destino, catalogo);
}