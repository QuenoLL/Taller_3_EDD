#pragma once
#include "Grafo.hpp"

class GrafoMatriz : public Grafo{
    private:
        vector<vector<int>> matriz;
        int arcos;

    public:
        GrafoMatriz(int n);
        void agregarArco(int u, int v) override;
        vector<int> vecinos(int u) const override;
        int numArcos() const override;
        
};