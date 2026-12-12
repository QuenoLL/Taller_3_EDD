#pragma once
#include "Buscador.hpp"

/**
 * Busqueda por anchura, explorando el grafo por niveles
 * usando una cola.
 * Siempre el primer camino que encuentre sera el de menos clicks.
 */
class BFS : public Buscador{
    public:
        Camino buscar(const Grafo& grafo, const Catalogo& catalogo, int origen, int destino)const override;

};