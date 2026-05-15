# Sistema Académico de Gestión de Estudiantes mediante ABB

Este proyecto ha sido desarrollado siguiendo las directrices técnicas de la **Universidad Técnica de Ambato**. Consiste en la implementación de un Sistema Académico modular utilizando la estructura de datos de **Árbol Binario de Búsqueda (ABB)** implementado de manera nativa tanto en **C++** como en **Java**.

## Especificaciones Técnicas
* **C++:** Uso nativo de punteros, manejo dinámico de memoria y recursividad para operaciones del árbol.
* **Java:** Programación Orientada a Objetos (POO), encapsulación estricta y referencias de objetos.
* **Algoritmia:** Operaciones de inserción, búsqueda, eliminación balanceada por sucesor inorden y recorridos en profundidad (*Inorden, Preorden, Postorden*) y en anchura (*BFS por niveles usando colas*).

---

## Instrucciones de Compilación y Ejecución

### 1. Ejecución en C++
Asegúrese de contar con un compilador de C++ (`g++`). Ejecute los siguientes comandos en su terminal:
```bash
cd cpp
g++ -std=c++11 main.cpp -o sistema_abb
./sistema_abb