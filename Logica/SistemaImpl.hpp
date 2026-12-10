#pragma once
#include <string>
#include <vector>
#include <memory>
#include "InterfazSistema.hpp"
#include "Buscador.hpp"
#include "../Dominio/Camino.hpp"
#include "../Dominio/Catalogo.hpp"
#include "../Estructuras/Grafo.hpp"
#include "../Estructuras/GrafoMatriz.hpp"
#include "../Estructuras/GrafoAdy.hpp"
#include "../Estructuras/GrafoArco.hpp"

using namespace std;

class SistemaImpl : public InterfazSistema {
private:
    Catalogo catalogo;

    // Quedan en nullptr si el modo elegido no construyó esa representación
    unique_ptr<Grafo> matriz;
    unique_ptr<Grafo> lista;
    unique_ptr<Grafo> arcos;

    unique_ptr<Buscador> bfs;
    unique_ptr<Buscador> dfs;

    // Representación que usan las consultas por consola (la primera disponible)
    Grafo* grafoActivo() const;

    // Busca con el algoritmo y el grafo dados, y traduce ids -> nombres
    Camino buscar(Buscador& algoritmo, const Grafo& grafo,
                  const string& origen, const string& destino) const;

public:
    SistemaImpl();
    ~SistemaImpl() override = default;

    void cargarDatos(const string& articulos,
                     const string& enlaces,
                     const string& modo) override;

    bool existeArticulo(const string& nombre) const override;

    Camino buscarBFS(const string& origen, const string& destino) override;
    Camino buscarDFS(const string& origen, const string& destino) override;

    void ejecutarExperimentos() override;
};