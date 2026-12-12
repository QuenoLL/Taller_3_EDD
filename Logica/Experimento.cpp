#include "Experimento.hpp"
#include "BFS.hpp"
#include "DFS.hpp"
#include <chrono>
#include <iostream>
#include <iomanip>

/**
 * Retorna una instancia de la clase experimento.
 */
Experimento::Experimento(int repeticiones){
    this->repeticiones = repeticiones;
}

/**
 * Agrega una instancia del struct Par en la respectiva lista.
 */
void Experimento::agregarPar(string origen, string destino){
    Par p;
    p.origen = origen;
    p.destino = destino;
    this->pares.push_back(p);
}

/**
 * Experimento con los 10 pares dados en el taller.
 */
void Experimento::cargarParesTaller(){
    agregarPar("Isaac_Newton", "The_Simpsons");
    agregarPar("Easter_Island", "Star_Wars");
    agregarPar("Linux", "Toy_Story");
    agregarPar("Toy_Story", "Linux");
    agregarPar("Google", "Vampire");
    agregarPar("Vampire", "Google");
    agregarPar("Scheme_programming_language", "Black_panther");
    agregarPar("Guitar", "AC_DC");
    agregarPar("Color_Graphics_Adapter", "Computer");
    agregarPar("Chile", "Chile");
}

/**
 * Repite la busqueda y retorna el promedio en ms. El reloj solo rodea a
 * buscar(): no se incluye la lectura de archivos ni la construccion del grafo.
 */
double Experimento::medirTiempo(const Buscador& buscador, const Grafo& grafo, 
    const Catalogo& catalogo, int origen, int destino) const{
    volatile int sumidero = 0; // evita que el compilador elimine la busqueda
    double totalMs = 0;

    for(int i = 0; i < this->repeticiones; i++){
        chrono::steady_clock::time_point inicio = chrono::steady_clock::now();
        Camino c = buscador.buscar(grafo, catalogo, origen, destino);
        chrono::steady_clock::time_point fin = chrono::steady_clock::now();

        sumidero = sumidero + c.getClics();
        totalMs += chrono::duration<double, milli>(fin - inicio).count();
    }
    return totalMs / this->repeticiones;
}

/**
 * Retorna los clicks de un camino en formato de string.
 */
string Experimento::clicsComoTexto(const Camino& camino) const{
    if(!camino.getExiste()){
        return "sin camino";
    }
    return to_string(camino.getClics());
}

/**
 * Ejecuta un experimento segun un grado dado, ya sea de cualquier tipo que sea.
 */
void Experimento::ejecutar(const Catalogo& catalogo, const Grafo& grafo, string nombreGrafo) const {
    BFS bfs;
    DFS dfs;

    cout << "=== " << nombreGrafo << " (" << this->repeticiones << " repeticiones por busqueda) ===" << endl;
    cout << left << setw(4) << "#" << setw(46) << "Origen -> Destino"
         << setw(13) << "BFS clics" << setw(13) << "DFS clics"
         << setw(13) << "BFS (ms)" << "DFS (ms)" << endl;

    for(size_t i = 0; i < this->pares.size(); i++){
        string o = this->pares[i].origen;
        string d = this->pares[i].destino;
        int idO = catalogo.obtenerId(o);
        int idD = catalogo.obtenerId(d);

        cout << left << setw(4) << (i + 1) << setw(46) << (o + " -> " + d);

        if(idO == -1 || idD == -1){
            cout << "articulo no encontrado en el catalogo" << endl;
            continue;
        }

        // Una busqueda para obtener los clics, y las repeticiones para el tiempo.
        Camino cBfs = bfs.buscar(grafo, catalogo, idO, idD);
        Camino cDfs = dfs.buscar(grafo, catalogo, idO, idD);
        double msBfs = medirTiempo(bfs, grafo, catalogo, idO, idD);
        double msDfs = medirTiempo(dfs, grafo, catalogo, idO, idD);

        cout << setw(13) << clicsComoTexto(cBfs) << setw(13) << clicsComoTexto(cDfs)
             << setw(13) << fixed << setprecision(3) << msBfs << msDfs << endl;
    }
    cout << endl;
}