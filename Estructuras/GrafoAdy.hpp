#pragma once
#include "Grafo.hpp"

class GrafoAdy: public Grafo{
    private:
        vector<vector<int>> listas;
        int arcos;

    public:
        GrafoAdy(int n);
        void agregarArco(int u, int v) override;
        vector<int> vecinos(int u) const override;
        int numArcos() const override;

};