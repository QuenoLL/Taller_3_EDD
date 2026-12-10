#include "Camino.hpp"

/**
 * Retorna una instancia de la clase Camino, la cual es el retorno 
 * de la busqueda, ya sea BFS o DFS.
 * Este constructor es para cuando no se haya un camino.
 * Sobrecarga de metodos.
 */
Camino::Camino() : existe(false) {}

/**
 * Retorna una instancia de la clase camino, la cual es el retorno
 * de la busqueda, yasea BFS o DFS.
 * Este constructor es para cuando se haya un camino.
 * Sobrecarga de metodos.
 */
Camino::Camino(const vector<string>& articulos)
    : articulos(articulos), existe(true) {}

/**
 * Indica si existe un camino, retornando un boleano.
 */
bool Camino::getExiste() const { return existe; }

/**
 * Retorna la cantidad e clicks en el camino entre articulos.
 */
int Camino::getClics() const {
    return existe ? (int)articulos.size() - 1 : -1;
}

/**
 * Retorna na liosta de los articulos en el camino.
 */
const vector<string>& Camino::getArticulos() const { return articulos; }

/**
 * toString de la instancia del camino.
 */
string Camino::toString() const {
    if (!existe) return "sin camino";
    string s;
    for (size_t i = 0; i < articulos.size(); i++) {
        if (i > 0) s += " -> ";
        s += articulos[i];
    }
    return s;
}