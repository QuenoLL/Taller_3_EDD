#pragma once
#include "Grafo.hpp"

class GrafoArco : public Grafo{
    private:
        struct Arco{
            int origen;
            int destino;
        };

        vector<Arco> listaArcos;

    public:
        GrafoArco(int n);
        void agregarArco(int u, int v) override;
        vector<int> vecinos(int u) const override;
        int numArcos() const override;

};