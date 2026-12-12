#pragma once
#include <string>
#include <vector>
#include "Buscador.hpp"
#include "../Dominio/Camino.hpp"
#include "../Dominio/Catalogo.hpp"
#include "../Estructuras/Grafo.hpp"
using namespace std;

/**
 * Ejecuta los experimentos del taller (tablas 1 y 2) sobre UNA
   representacion del grafo a la vez, para poder construir una sola
   forma de guardar el grafo por ejecucion (tabla 3 de memoria).
   Para cada par de articulos corre BFS y DFS, registra los clics del
   camino encontrado y el tiempo promedio de la busqueda.
 */
class Experimento{
    private:
        struct Par{
            string origen;
            string destino;
        };

        vector<Par> pares;
        int repeticiones; // veces que se repite cada busqueda (10 en el taller)

        // Repite la busqueda "repeticiones" veces y retorna el tiempo
        // promedio en milisegundos. Mide solo la busqueda.
        double medirTiempo(const Buscador& buscador, const Grafo& grafo, 
            const Catalogo& catalogo, int origen, int destino) const;

        // Retorna los clics como texto, o "sin camino" si no existe.
        string clicsComoTexto(const Camino& camino) const;

    public:
        Experimento(int repeticiones = 10);

        // Agrega un par de prueba (por ejemplo, el par 11 a eleccion).
        void agregarPar(string origen, string destino);

        // Agrega los pares 1 a 10 del enunciado.
        void cargarParesTaller();

        // Corre BFS y DFS en todos los pares sobre "grafo" e imprime, por
        // cada par: clics de BFS y DFS, y tiempo promedio (ms) de cada uno.
        // "nombreGrafo" solo se usa para titular la salida
        // (ej: "Matriz de adyacencia").
        void ejecutar(const Catalogo& catalogo, const Grafo& grafo, string nombreGrafo) const ;
};