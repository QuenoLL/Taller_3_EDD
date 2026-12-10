#pragma once
#include <string>
#include <vector>

using namespace std;

class Catalogo{
    private:
        vector<string> titulos;
        bool ordenado;

    public:
        Catalogo();
        void agregarArticulo(string titulo);
        void finalizar();
        int obtenerId(string titulo) const;
        string obtenerTitulo(int id) const;
        int cantidad() const;
};