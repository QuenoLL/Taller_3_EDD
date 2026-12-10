#include "Buscador.hpp"

/**
 * Retorna una instancia del camino de un origen y destino, de manera que se tengan los articulos entre medio.
 */
Camino Buscador::reconstruirCamino(const vector<int>& padre, int origen, int destino, const Catalogo& catalogo) const{
    if(destino < 0 || destino >= (int)padre.size() || padre[destino] == -1){
        return Camino();
    }

    vector<string> articulos;
    int actual = destino;
    while(actual != origen){
        articulos.push_back(catalogo.obtenerTitulo(actual));
        actual = padre[actual];
        if(actual == -1){
            return Camino(); // Cadena rota, por seguridad, sin camino.
        }
    }
    articulos.push_back(catalogo.obtenerTitulo(origen));

    // Se armo de destino a origen, asi que se invierte.
    vector<string> resultado;
    for(int i = (int)articulos.size() - 1; i >= 0; i--){
        resultado.push_back(articulos[i]);
    }
    return Camino(resultado);
}