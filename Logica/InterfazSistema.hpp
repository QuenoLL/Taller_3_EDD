#pragma once
#include <string>
#include "../Dominio/Camino.hpp"

using namespace std;

/**
 * Interfaz principal del sistema de busqueda, Define el contrato para la carga y
 * Consulta caminos
 */
class InterfazSistema{

    public:
        /**
          * Carga articulos y enlaces y construye las representaciones del grafo segun el modo
          * Retorna true si ambos archivos se leyeron bien, false d elo contrario.
        */

        virtual bool cargarDatos(const string& articulos, const string& enlaces, const string& modo) = 0;

        /**
         * Verifica si existe
         */

        virtual bool existeArticulo(const string& nombre) const = 0;

        /**
         * Indica si existe grafo o no
         */

        virtual bool tieneGrafoActivo() const = 0;

        /**
         * Busca camino de origen hasta destino aplicando busqueda en anchura 
         */
        virtual Camino buscarBFS(const string& origen, const string& destino) = 0;

        /**
         * Busca camino de origen hasta destino aplicando busqueda en profundidad
         */
        virtual Camino buscarDFS(const string& origen, const string& destino) = 0;

        /**
         * Registra un par de articulos extra para probarlo
         */
        virtual void agregarParExperimento(const string& origen, const string& destino) = 0;

        /**
         * Ejecuta los experimentos de clics y tiempo promedio sobre cada representación del grafo
         */

        virtual void ejecutarExperimentos() = 0;

        virtual ~InterfazSistema() = default;

};