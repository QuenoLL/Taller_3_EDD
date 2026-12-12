#include "GrafoAdy.hpp"

/**
 * Retorna una instancia de grafo representado por una lista
 * de adyacencia.
 */
GrafoAdy::GrafoAdy(int n) : Grafo(n), listas(n), arcos(0){
}

/**
 * Agrega a la lista de arcos de un vector en especifico otra relacion, arco.
 */
void GrafoAdy::agregarArco(int u, int v){
    if(u < 0 || u >= n || v < 0 || v >= n) return;

    for(size_t i = 0; i < listas[u].size(); i++){// Con esto controlamos el duplicado xd
        if(listas[u][i] == v){
            return; 
        }
    }

    listas[u].push_back(v);
    arcos++;
}

/**
 * Retorna una lista de los vecinos o arcos que tenga un vector objetivo.
 */
vector<int> GrafoAdy::vecinos(int u) const {
    if(u < 0 || u >= n) return vector<int>();

    return listas[u];
}

/**
 * Retorna el numero de arcos totales.
 */
int GrafoAdy::numArcos() const{
    return arcos;
}

