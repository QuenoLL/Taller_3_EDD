ntegrantes:

1.- Matías Núñez González / Rut: 22.256.666-5 / Usuario: Manugooo / Carrera: ICCI / Paralelo: C1

2.- Eugenio Cortés Egaña / Rut: 22.405.687-7 / Usuario: QuenoLL / Carrera: ICCI / Paralelo: C1

Wikipedia es, en el fondo, un grafo gigante: cada artículo es un vértice y cada hipervínculo de un artículo
a otro es una arista dirigida. Este taller construye ese grafo desde dos archivos de texto y permite recorrerlo 
para responder preguntas como:

1.-¿Qué artículos se alcanzan desde uno dado?
2.-¿En qué orden se visitan al explorar por niveles (BFS) o en profundidad (DFS)?
3.- ¿Cuál es la menor cantidad de clics entre dos artículos?
4.- ¿Cómo cambia el rendimiento según cómo se represente el grafo?

El objetivo pedagógico es implementar y comparar las tres formas clásicas de representar un grafo, todo desde cero,
Aclarar que en este taller se eligio no ocupar Hash-map o clave valor para una dinamica mas orientada a estrucutras de datos
vistas en el curso.

Decisiones de diseño:

Decisión	Motivo:
Sin map / unordered_map.
Vector ordenado + búsqueda binaria en Catalogo	Reemplaza a un diccionario: traducir un nombre a id cuesta O(log V).
El grafo solo conoce ids (enteros)	Mantiene las estructuras desacopladas del dominio y reutilizables.
Sin clase Lector	La lectura de articulos.txt y enlaces.txt la hace el sistema implementado: evita una clase que solo tendría una función.
InterfazSistema + implementación	Permite cambiar la implementación (o la representación del grafo) sin tocar main.
Clase base Grafo con vector	Concentra lo común a las tres representaciones y evita repetir código.
Tres carpetas (dominio, lógica, estructuras)	Separación clara de responsabilidades.
Patrón de diseño Strategy para los distintos tipos de grafos y su método buscar.

Compilacion:
Se debe ejecutar primeramente: g++ -O2 -std=c++17 Dominio/*.cpp Estructuras/*.cpp Logica/*.cpp -o taller3
y luego: ./taller3

Esta compilación sirve para todos los sistemas, tanto Windows, Linux y Mac.

Estructura del proyecto:

taller3/
├── main.cpp
├── dominio/
│   └── Catalogo.hpp          -> traduce nombre ↔ id (vector ordenado + búsqueda binaria)
├── logica/
│   ├── InterfazSistema.hpp   -> contrato del sistema
│   └── Sistema.hpp           -> implementación: lee archivos y orquesta
├── estructuras/
│   ├── Grafo.hpp             -> clase base (padre) con vector
│   ├── GrafoMatriz.hpp
│   ├── GrafoListaAdyacencia.hpp
│   └── GrafoArco.hpp
├── datos/
│   ├── articulos.txt
│   └── enlaces.txt
└── README.md

Ejemplo de uso:
=== Grafo de Wikipedia ===
Representación activa: lista de adyacencia
Artículos cargados: 120
Enlaces cargados:   548

1) BFS desde un artículo
2) DFS desde un artículo
3) Cambiar representación
0) Salir

> 1
Artículo de inicio: Chile

BFS desde "Chile":
  Nivel 0: Chile
  Nivel 1: Santiago de Chile, Valparaíso, Región de Coquimbo
  Nivel 2: ...
Artículos alcanzados: 87



