#include "GrafoMatriz.hpp"

/**
 * Constructor del grafo matriz, inicializa primeramente el constructor
 * del padre con el operador ":", para luego llamar al constructor de
 * GrafoMatriz.
 */
GrafoMatriz::GrafoMatriz(int n) : Grafo(n), matriz(n, vector<int>(n, 0)), arcos(0){
}

/**
 * Agrega una arco, relacion entre dos vectores directamente en 
 * la matriz de adyacencia.
 */
void GrafoMatriz::agregarArco(int u, int v){
    if(u < 0 || u >= n || v < 0 || v >= n) return;

    if(matriz[u][v] == 0){
        matriz[u][v] = 1;
        arcos++;
    }
}

/**
 * Retorna una lista llena de los vecinos de un vector en especifico.
 */
vector<int> GrafoMatriz::vecinos(int u) const {
    vector<int> resultado;
    if(u < 0 || u >= n) return resultado;

    for(int v = 0; v < n; v++){
        if(matriz[u][v] == 1){
            resultado.push_back(v);
        }
    }

    return resultado;
}

/**
 * Retorna la cantidad de arcos, relaciones entre vectores
 * que tengo la matriz de adyacencia.
 */
int GrafoMatriz::numArcos() const{
    return arcos;
}

