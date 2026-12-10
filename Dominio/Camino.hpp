#pragma once
#include <string>
#include <vector>

using namespace std;

class Camino {
    private:
        vector<string> articulos;
        bool existe;

    public:
        Camino();                                      
        Camino(const vector<string>& articulos);       

        bool getExiste() const;
        int getClics() const;                          
        const vector<string>& getArticulos() const;
        string toString() const;                       
};