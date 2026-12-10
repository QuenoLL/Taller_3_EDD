#include "Camino.hpp"

Camino::Camino() : existe(false) {}

Camino::Camino(const vector<string>& articulos)
    : articulos(articulos), existe(true) {}

bool Camino::getExiste() const { return existe; }

int Camino::getClics() const {
    return existe ? (int)articulos.size() - 1 : -1;
}

const vector<string>& Camino::getArticulos() const { return articulos; }

string Camino::toString() const {
    if (!existe) return "sin camino";
    string s;
    for (size_t i = 0; i < articulos.size(); i++) {
        if (i > 0) s += " -> ";
        s += articulos[i];
    }
    return s;
}