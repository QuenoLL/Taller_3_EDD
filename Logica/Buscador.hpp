#pragma once
#include <vector>
#include "../Dominio/Camino.hpp"
#include "../Dominio/Catalogo.hpp"
#include "../Estructuras/Grafo.hpp"

using namespace std;

/**
 * Clase padre de los algoritmos de busqueda BFS y DFS.
 * Donde define que se hace y el hijo el como, en terminos de busqueda.
 * Aplicando el patron de diseño Strategy.
 */
class Buscador{
    protected:
    /**
     * Retorna un camino, dado que la funcion se encarga de reconstruir el camino entre dos articulos
     * partiendo de la misma base que seria la lista padre con los respectivos titulos.
     */
        Camino reconstruirCamino(const vector <int>& padre, int origen, int destino, const Catalogo& catalogo) const;

    public:
        /**
         * Busca y retorna el camino segun el origen y destino del parametro de la funcion.
         */
        virtual Camino buscar(const Grafo& grafo, const Catalogo& catalogo, int origen, int destino) const = 0;
        virtual ~Buscador(){}
};