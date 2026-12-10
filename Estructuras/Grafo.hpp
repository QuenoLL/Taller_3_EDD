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
        int numVertices(){
            return n;
        }

        virtual void agregarArco(int u, int v) = 0;
        virtual vector<int> vecinos(int u) = 0;
        virtual int numArcos() const = 0;


        virtual ~Grafo();


};