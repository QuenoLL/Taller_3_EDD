#include "SistemaImpl.hpp"
#include "BFS.hpp"
#include "DFS.hpp"
#include "Experimento.hpp"
#include "../Estructuras/GrafoMatriz.hpp"
#include "../Estructuras/GrafoAdy.hpp"
#include "../Estructuras/GrafoArco.hpp"
#include <fstream>
#include <iostream>

/**
 * Constructor
 */

 SistemaImpl::SistemaImpl():bfs(new BFS()), dfs(new DFS()){

 }
 /**
  * Retorna la primera representación del grafo construida 
  * Prioriza lista de adyacencia por ser la mpas rapida
  */

  Grafo* SistemaImpl::grafoActivo()  const{
    if(lista) return lista.get();
    if(matriz) return matriz.get();
    if(arcos) return arcos.get();
    return nullptr;
  }

  /**
   * Convierte tutlos de origen y destino a su ids en el catalogo y delega busqueda en algoritmo recibid
   */
  Camino SistemaImpl::buscar(const Buscador& algoritmo, const Grafo& grafo, 
    const string& origen, const string& destino) const{
        int idOrigen = catalogo.obtenerId(origen);
        int idDestino = catalogo.obtenerId(destino);

        if(idOrigen == -1 || idDestino == -1){
            return Camino();
        }
        return algoritmo.buscar(grafo, catalogo, idOrigen, idDestino);
    }

    /**
     * Lee los archivos de articulos y enlaces, construyendo solo las representaciones del grafo
     */

    bool SistemaImpl::cargarDatos(const string& articulos, const string& enlaces, const string& modo){
        bool construirMatriz = (modo == "matriz" || modo == "todos");
        bool construirLista = (modo == "lista" || modo == "todos");
        bool construirArcos = (modo == "arcos" || modo == "todos");
        bool modoNinguno = (modo == "ninguno");

        if(!construirMatriz && !construirLista && !construirArcos && !modoNinguno){
            cerr << "Error: Modo de carga inválido (" << modo << ")." << endl;
            return false;
        }

        matriz.reset();
        lista.reset();
        arcos.reset();
        catalogo = Catalogo();

        //Lectura
        ifstream archivoArticulos(articulos);
        if(!archivoArticulos.is_open()){
            cerr << "Error: No se pudo abrir el archivo de articulos: " << articulos << endl;
            return false;
        }

        string titulo;
        while(archivoArticulos >> titulo){
            catalogo.agregarArticulo(titulo);
        }
        archivoArticulos.close();
        catalogo.finalizar();

        //Si el modo es ninguno no se construye grafo
        if(modoNinguno){
            return true;
        }
        int n = catalogo.cantidad();
        if(construirMatriz) matriz.reset(new GrafoMatriz(n));
        if(construirLista) lista.reset(new GrafoAdy(n));
        if (construirArcos) arcos.reset(new GrafoArco(n));

        // Lectura de enklaces y carga de arcos

        ifstream archivoEnlaces(enlaces);
        if(!archivoEnlaces.is_open()){
            cerr << "Error: No se pudo abrir el archivo de enlaces: " << enlaces << endl;
            return false;
        }
        string origen, destino;
        while(archivoEnlaces >> origen >> destino){
            int u = catalogo.obtenerId(origen);
            int v = catalogo.obtenerId(destino);
            if(u ==-1 || v == -1){
                continue;
            }
            if(matriz) matriz -> agregarArco(u, v);
            if(lista) lista -> agregarArco(u, v);
            if (arcos) arcos -> agregarArco(u, v);
        }
        archivoEnlaces.close();
        
        return true;


    }

    /**
     * Retorna true si el articulo existe en el catalogo cargado
     */
    bool SistemaImpl::existeArticulo(const string& nombre) const{
        return catalogo.obtenerId(nombre) != -1;
    }

   /**
    * Retorna true si hay al menos unarepresetancion del grafo 
    */
    
    bool SistemaImpl::tieneGrafoActivo() const{
        return grafoActivo() != nullptr;
    }

    /**
     * Ejecuta BFS sobre el grafo activo entre origen y destino
     */

     Camino SistemaImpl::buscarBFS(const string& origen, const string& destino){
        Grafo* g = grafoActivo();
        if(!g){
            return Camino();
        }
        return buscar(*bfs, *g, origen, destino);
     }

     /**
      * EJecuta dfs sobre el grafo activo 
      */

      Camino SistemaImpl::buscarDFS(const string& origen, const string& destino){
        Grafo* g = grafoActivo();
        if (!g){
            return Camino();
        }
        return buscar(*dfs, *g, origen, destino);
      }

      /**
       * Regista un par extra para probfarlo 
       */
      void SistemaImpl::agregarParExperimento(const string& origen, const string& destino){
        paresExtra.push_back(make_pair(origen,destino));
      }
      
      /**
       * Ejecuta la bateria de experimentos sobre cada representacion del grafo construido
       */
      void SistemaImpl::ejecutarExperimentos(){
        if(!tieneGrafoActivo()){
            cout << "No hay ningun grafo construido para ejecutar experimentos." << endl;
            return;
        }
        Experimento exp(10);
        exp.cargarParesTaller();

        for(size_t i = 0; i < paresExtra.size(); i++){
            exp.agregarPar(paresExtra[i].first, paresExtra[i].second);
        }
        
        if(matriz){
            exp.ejecutar(catalogo, *matriz, "Matriz de adyacencia");
        }
        if(lista){
            exp.ejecutar(catalogo, *lista, "Lista de adyacencia");
        }
        if(arcos){
            exp.ejecutar(catalogo, *arcos, "Lista de Arcos");
        }
      }