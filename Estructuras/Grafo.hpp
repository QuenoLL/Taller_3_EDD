#pragma once
#include <vector>
using namespace std;


class Grafo{
    protected:
        int n; //Numero de vertices que contenga el grafo.
    public:
        Grafo(int n){
            this-> n = n;
        }
        int numVertices() const {
            return n;
        }

        virtual void agregarArco(int u, int v) = 0;
        virtual vector<int> vecinos(int u) const = 0;
        virtual int numArcos() const = 0;


        virtual ~Grafo() = default;


};