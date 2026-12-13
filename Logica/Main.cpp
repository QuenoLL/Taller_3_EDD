#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include "SistemaImpl.hpp"

using namespace std;

/**
 * Imprime el resultado de una busqueda
 */
void mostrarResultado(const string& algoritmo, const Camino& camino) {
    if(camino.getExiste()){
        cout << algoritmo << " (" << camino.getClics() << " clics): " << camino.toString() << endl;
    } else{
        cout << algoritmo << ": sin camino" << endl;
    }
}

/**
 * Permite seleccionar que grafoo construir
 * Si se pasa un argumento lo usa
 */

 string seleccionarModo(int argc, char* argv[]){
    if (argc >= 2){
        return string(argv[1]);
    }
    int opcion = 0;
    while (true){
        cout << "=== Seleccion de representacion del grafo === " << endl;
        cout << "1. Sin construir ningun grafo " << endl;
        cout << "2. Solo matriz de adyacencia   " << endl;
        cout << "3. Solo lista de adyacencia  " << endl;
        cout << "4. Solo lista de arcos " << endl;
        cout << "5. Todas las representaciones  " << endl;
        cout << "Seleccione una opcion (1..5):  " << endl;

        if (!(cin >> opcion)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout << "Entrada inválida. Intente nuevamente. \n" <<endl;
            continue;
        }
        switch(opcion){
            case 1: return "ninguno";   
            case 2: return "matriz";
            case 3: return "lista";
            case 4: return "arcos";
            case 5: return "todos";
            default:
            cout << "Opcion fuera de rango. Intente nuevamente. \n" << endl;
        }
    }
 }

 /** 
  * SOlicita un articulo para origen y otro para destino, los valida y muestras sus caminos
  */

  void consultarCamino(InterfazSistema& sistema) {
    if (!sistema.tieneGrafoActivo()){
        cout << "No hay ningun grafo construido en este modo de ejecución" << endl;
        return;
    }

    string origen, destino;
    cout << "Origen: ";
    cin >> origen;
    cout << "Destino: ";
    cin >> destino;

    bool existeOrigen = sistema.existeArticulo(origen);
    bool existeDestino = sistema.existeArticulo(destino);

    if(!existeOrigen || !existeDestino){
        if(!existeOrigen){
            cout << "El artículo de origen '" << origen << "' no existe en el catálogo." << endl;
        }
        if(!existeDestino){
            cout << "El artículo de destino '" << destino << "' no existe en el catálogo." << endl;
        }
        return;
    }
    
    Camino caminoBFS = sistema.buscarBFS(origen, destino);
    Camino caminoDFS = sistema.buscarDFS(origen, destino);

    mostrarResultado ("BFS", caminoBFS);
    mostrarResultado ("DFS", caminoDFS);
  }

  /**
   * Permite registrar un par extra para probarlo 
   */

   void registrarParExtra(InterfazSistema& sistema){
    string origen, destino;
    cout << "Artículo de origen para el par adicional: ";
    cin >> origen; 
    cout << "Artículo de destino para el par adicional: ";
    cin >> destino;

    if(!sistema.existeArticulo(origen) || !sistema.existeArticulo(destino)){
        cout << "Advertencia: uno o ambos articulos no existen en el catálogo." << endl;
        return;
    }
    sistema.agregarParExperimento (origen, destino);
    cout << "Par registrado correctamente: " << origen << " -> " << destino << endl;
}

/**
 * Entrada, carga los datos segun el modo y despliega menu
 */

 int main (int argc, char* argv[]){
    const string rutaArticulos = "txts/articulos.txt";
    const string rutaEnlaces = "txts/enlaces.txt";

    string modo = seleccionarModo(argc, argv);

    unique_ptr<InterfazSistema> sistema (new SistemaImpl());

    cout << "/nCargando datos en modo '" << modo << "'..."<< endl;
    if(!sistema -> cargarDatos(rutaArticulos, rutaEnlaces, modo)){
        cerr << "No se pudieron cargar los datos. Verifique que ejecuta el programa "
        << " desde la carpeta raiz del proyecto (donde esta la carpeta txts/)." << endl;
        return 1;
    }
    cout << "Datos cargados correctamente .\n" << endl;

    int opcion = 0;
    while (opcion != 4){
        cout << "=== Menu Taller 3 - Red de Wikipedia ===" << endl;
        cout << "1. Consultar camino entre dos articulos (BFS y DFS)" << endl;
        cout << "2. Agregar par adicional para experimentos (Par 11)" << endl;
        cout << "3. Ejecutar experimentos del taller (Tablas 1 y 2)" << endl;
        cout << "4. Salir" << endl;
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion )){
            cin.clear();
            cin.ignore(numeric_limits <streamsize> ::max(), '\n');
            cout << "Entrada invalida. \n" << endl;
            continue;
        }
        cout << endl;
        switch (opcion){
            case 1:
            consultarCamino(*sistema);
            break;
            case 2:
            registrarParExtra(*sistema);
            break;
            case 3:
            sistema -> ejecutarExperimentos();
            break;
            case 4:
            cout << "Saliendo del programa..." << endl; 
            break;
            default:
            cout << "Opcion no válida. " << endl;
            break;
        }
        cout << endl;
    }
    return 0;
 }