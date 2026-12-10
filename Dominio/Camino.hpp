#pragma once
#include <string>
#include <vector>

using namespace std;

class Camino {
    private:
        vector<string> articulos;
        bool existe;

    public:
        Camino();                                      // sin camino
        Camino(const vector<string>& articulos);       // camino encontrado

        bool getExiste() const;
        int getClics() const;                          // artículos - 1, o -1 si no existe
        const vector<string>& getArticulos() const;
        string toString() const;                       // "A -> B -> C" o "sin camino"
};