#include "GrafoAdy.hpp"

/**
 * Retorna una instancia de grafo representado por una lista
 * de adyacencia.
 */
GrafoAdy::GrafoAdy(int n) : Grafo(n){
}

/**
 * Agrega a la lista de arcos de un vector en especifico otra relacion, arco.
 */
void GrafoAdy::agregarArco(int u, int v){
    if(u < 0 || u >= 0 || v < 0 || v >= 0) return;

    for(size_t i = 0; i < listas[u].size(); i++){// Con esto controlamos el duplicado xd
        if(listas[u][i] == v){
            return; 
        }
    }

    listas[u].push_back(v);
    arcos++;
}

vector<int> GrafoAdy::vecinos(int u){
    if(u < 0 || u >= n) return vector<int>();

    return listas[u];
}

int GrafoAdy::numArcos() const{
    return arcos;
}

