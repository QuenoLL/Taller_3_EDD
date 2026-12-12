#pragma once
#include "Buscador.hpp"

/**
 * Busqueda en profundidad, donde se avanza por un camino hasta donde se puede 
 * y retrocede cuando no hay mas salidas, usando una pila.
 * Al encontrarse el camino no necesariamente es el mas corto.
 */
class DFS : public Buscador{
    public:
        Camino buscar(const Grafo& grafo, const Catalogo& catalogo, int origen, int destino)const override;
};