#include "GrafoArco.hpp"

/**
 * Retorna una instancia de un grafo de lista de arcos.
 */
GrafoArco::GrafoArco(int n) : Grafo(n){
}

/**
 * Inserta una instancia de la clase Arco en la listade arcos
 * del grafo de lista de arcos.
 */
void GrafoArco::agregarArco(int u, int v){
    if(u < 0 || u >= n || v < 0 || v >= n) return;

    Arco a;
    a.origen = u;
    a.destino = v;
    listaArcos.push_back(a);
}

/**
 * Retorna una lista con los vecinos, vectores que tienen una relacion, arco, con
 * un vector objetivo.
 */
vector<int> GrafoArco::vecinos(int u) const{
    vector<int> resultado;

    if(u < 0 || u >= n) return resultado;

    for(size_t i = 0; i < listaArcos.size(); i++){
        if(listaArcos[i].origen == u){
            resultado.push_back(listaArcos[i].destino);
        }
    }
    return resultado;
}

/**
 * Retorna la cantidad de arcos con los que cuenta la lista de arcos.
 */
int GrafoArco::numArcos() const{
    return (int)listaArcos.size();
}