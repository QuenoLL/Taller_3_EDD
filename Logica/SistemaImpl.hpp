#pragma once
#include <string>
#include <vector>
#include <utility>
#include <memory>
#include "InterfazSistema.hpp"
#include "Buscador.hpp"
#include "../Dominio/Camino.hpp"
#include "../Dominio/Catalogo.hpp"
#include "../Estructuras/Grafo.hpp"

using namespace std;

/**
 * Implementacion
 * Administra catalogo, representaciones del grafo, buscadores, y la jeecucion de experimentos
 */

class SistemaImpl : public InterfazSistema {
private:
    Catalogo catalogo;

    // Quedan en nullptr si el modo elegido no construyó esa representación
    unique_ptr<Grafo> matriz;
    unique_ptr<Grafo> lista;
    unique_ptr<Grafo> arcos;

    unique_ptr<Buscador> bfs;
    unique_ptr<Buscador> dfs;

//Pares extra
 
    vector<pair<string, string>> paresExtra;

    // Representación que usan las consultas por consola (la primera disponible)
    Grafo* grafoActivo() const;

    // Busca con el algoritmo y el grafo dados, y traduce ids -> nombres
    Camino buscar(const Buscador& algoritmo, const Grafo& grafo,
                  const string& origen, const string& destino) const;

public:
    SistemaImpl();
    ~SistemaImpl() override = default;

    bool cargarDatos(const string& articulos, const string& enlaces, const string& modo) override;

    bool existeArticulo(const string& nombre) const override;
    
    bool tieneGrafoActivo() const override;

    Camino buscarBFS(const string& origen, const string& destino) override;
    Camino buscarDFS(const string& origen, const string& destino) override;

    void agregarParExperimento(const string& origen, const string& destino) override;
    void ejecutarExperimentos() override;
};