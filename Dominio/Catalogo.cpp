#include "Catalogo.hpp"
#include <algorithm>

/**
 * Retorna una instancia de la clase catalogo, la cual 
 * se encarga de asociar los articulos a un id, dado que
 * no ocupare hash map.
 */
Catalogo::Catalogo(){
    this->ordenado = false;
}

/**
 * Agrega un articulo a la lista  de titulos, se entiende que la 
 * posicion en la lista es su id.
 */
void Catalogo::agregarArticulo(string titulo){
    this->titulos.push_back(titulo);
    this->ordenado = false;
}

/**
 * Ordena alfabeticamente los titulos y elimina los titulos repetidos
 * para que cada uno tengo un unico id.
 */
void Catalogo::finalizar(){
    sort(this->titulos.begin(), this->titulos.end());
    this->titulos.erase(unique(this->titulos.begin(), this->titulos.end()), this->titulos.end());
    this->ordenado = true;
}

/**
 * Retorna el id del articulo objetivo.
 * Se entiende que al no usar hash map la busqueda de un id seria O(n),
 * pero al realizar una busqueda binaria lo disminuimos a O(log n).
 */
int Catalogo::obtenerId(string titulo) const{
    if(!this->ordenado){
        return -1; // hay que llamar a finalizar() antes de consultar
    }
    int izq = 0;
    int der = (int)this->titulos.size() - 1;
    while(izq <= der){
        int medio = izq + (der - izq) / 2;
        if(this->titulos[medio] == titulo){
            return medio;
        }
        if(this->titulos[medio] < titulo){
            izq = medio + 1;
        }else{
            der = medio - 1;
        }
    }
    return -1;
}

/**
 * Retorna el articulo de un id en especifico.
 */
string Catalogo::obtenerTitulo(int id) const{
    if(id < 0 || id >= (int)this->titulos.size()){
        return "";
    }
    return this->titulos[id];
}

/**
 * Retorna la cantidad de articulos totales que hay.
 */
int Catalogo::cantidad() const{
    return (int)this->titulos.size();
}