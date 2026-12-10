#pragma once
#include <string>
#include "../Dominio/Camino.hpp"

using namespace std;

class InterfazSistema{

    public:

        virtual void cargarDatos(const string& articulos, const string& enlaces, const string& modo) = 0;
        virtual bool existeArticulo(const string& nombre) = 0;
        virtual Camino buscarBFS(const string& origen, const string& destino) = 0;
        virtual Camino buscarDFS(const string& origen, const string& destino) = 0;

        virtual void ejecutarExperimentos() = 0;

        virtual ~InterfazSistema() = 0;

};