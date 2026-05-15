#include <iostream>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

// Estructura para almacenar los datos del estudiante
struct Estudiante {
    string cedula;
    string apellidos;
    string nombres;
    double notaFinal;
    string carrera;
    int nivel;
};

// Estructura del Nodo del Arbol Binario de Busqueda (ABB)
struct Nodo {
    Estudiante estudiante;
    Nodo* izquierdo;
    Nodo* derecho;

    Nodo(Estudiante est) {
        this->estudiante = est;
        this->izquierdo = nullptr;
        this->derecho = nullptr;
    }
};

// --- FUNCIONES OBLIGATORIAS ---

// 1. Insertar Estudiante (Organizado por el campo 'cedula' como clave)
Nodo* insertarEstudiante(Nodo* raiz, Estudiante est) {
    if (raiz == nullptr) {
        return new Nodo(est);
    }
    if (est.cedula < raiz->estudiante.cedula) {
        raiz->izquierdo = insertarEstudiante(raiz->izquierdo, est);
    } else if (est.cedula > raiz->estudiante.cedula) {
        raiz->derecho = insertarEstudiante(raiz->derecho, est);
    } else {
        cout << "\n[Error] La cedula ya existe en el sistema.\n";
    }
    return raiz;
}

// 2. Buscar Estudiante por Cedula
Nodo* buscarEstudiante(Nodo* raiz, string cedula) {
    if (raiz == nullptr || raiz->estudiante.cedula == cedula) {
        return raiz;
    }
    if (cedula < raiz->estudiante.cedula) {
        return buscarEstudiante(raiz->izquierdo, cedula);
    }
    return buscarEstudiante(raiz->derecho, cedula);
}

// Funcion auxiliar para encontrar el nodo con el valor minimo (sucesor inorden)
Nodo* encontrarMinimo(Nodo* nodo) {
    Nodo* actual = nodo;
    while (actual && actual->izquierdo != nullptr) {
        actual = actual->izquierdo;
    }
    return actual;
}

// 3. Eliminar Estudiante
Nodo* eliminarEstudiante(Nodo* raiz, string cedula) {
    if (raiz == nullptr) return raiz;

    if (cedula < raiz->estudiante.cedula) {
        raiz->izquierdo = eliminarEstudiante(raiz->izquierdo, cedula);
    } else if (cedula > raiz->estudiante.cedula) {
        raiz->derecho = eliminarEstudiante(raiz->derecho, cedula);
    } else {
        // Nodo con un solo hijo o sin hijos
        if (raiz->izquierdo == nullptr) {
            Nodo* temp = raiz->derecho;
            delete raiz;
            return temp;
        } else if (raiz->derecho == nullptr) {
            Nodo* temp = raiz->izquierdo;
            delete raiz;
            return temp;
        }
        // Nodo con dos hijos: Obtener el sucesor inorden (el mas menor del subarbol derecho)
        Nodo* temp = encontrarMinimo(raiz->derecho);
        raiz->estudiante = temp->estudiante;
        raiz->derecho = eliminarEstudiante(raiz->derecho, temp->estudiante.cedula);
    }
    return raiz;
}

// Mostrar los datos de un estudiante de manera ordenada
void imprimirEstudiante(Estudiante est) {
    cout << "Cedula: " << est.cedula << " | " << est.apellidos << " " << est.nombres 
         << " | Nota: " << est.notaFinal << " | Carr: " << est.carrera << " | Niv: " << est.nivel << "\n";
}

// 4. Recorrido Inorden (Izquierda - Raiz - Derecha)
void recorridoInorden(Nodo* raiz) {
    if (raiz != nullptr) {
        recorridoInorden(raiz->izquierdo);
        imprimirEstudiante(raiz->estudiante);
        recorridoInorden(raiz->derecho);
    }
}

// 5. Recorrido Preorden (Raiz - Izquierda - Derecha)
void recorridoPreorden(Nodo* raiz) {
    if (raiz != nullptr) {
        imprimirEstudiante(raiz->estudiante);
        recorridoPreorden(raiz->izquierdo);
        recorridoPreorden(raiz->derecho);
    }
}

// 6. Recorrido Postorden (Izquierda - Derecha - Raiz)
void recorridoPostorden(Nodo* raiz) {
    if (raiz != nullptr) {
        recorridoPostorden(raiz->izquierdo);
        recorridoPostorden(raiz->derecho);
        imprimirEstudiante(raiz->estudiante);
    }
}

// 7. Recorrido Por Niveles (BFS - Utiliza una cola)
void recorridoPorNiveles(Nodo* raiz) {
    if (raiz == nullptr) return;
    queue<Nodo*> cola;
    cola.push(raiz);

    while (!cola.empty()) {
        Nodo* actual = cola.front();
        cola.pop();
        imprimirEstudiante(actual->estudiante);

        if (actual->izquierdo != nullptr) cola.push(actual->izquierdo);
        if (actual->derecho != nullptr) cola.push(actual->derecho);
    }
}

// 8. Contar Nodos (Total de estudiantes)
int contarNodos(Nodo* raiz) {
    if (raiz == nullptr) return 0;
    return 1 + contarNodos(raiz->izquierdo) + contarNodos(raiz->derecho);
}

// 9. Calcular Altura
int calcularAltura(Nodo* raiz) {
    if (raiz == nullptr) return -1; // Definicion base: arbol vacio tiene altura -1 o 0 si es un nodo raiz
    return 1 + max(calcularAltura(raiz->izquierdo), calcularAltura(raiz->derecho));
}

// 10. Buscar Nota Mayor
void buscarNotaMayor(Nodo* raiz, Nodo*& mayor) {
    if (raiz == nullptr) return;
    if (mayor == nullptr || raiz->estudiante.notaFinal > mayor->estudiante.notaFinal) {
        mayor = raiz;
    }
    buscarNotaMayor(raiz->izquierdo, mayor);
    buscarNotaMayor(raiz->derecho, mayor);
}

// 11. Buscar Nota Menor
void buscarNotaMenor(Nodo* raiz, Nodo*& menor) {
    if (raiz == nullptr) return;
    if (menor == nullptr || raiz->estudiante.notaFinal < menor->estudiante.notaFinal) {
        menor = raiz;
    }
    buscarNotaMenor(raiz->izquierdo, menor);
    buscarNotaMenor(raiz->derecho, menor);
}

// 12. Mostrar Aprobados (Nota >= 7.0 segun reglamento estandar)
void mostrarAprobados(Nodo* raiz) {
    if (raiz != nullptr) {
        mostrarAprobados(raiz->izquierdo);
        if (raiz->estudiante.notaFinal >= 7.0) {
            imprimirEstudiante(raiz->estudiante);
        }
        mostrarAprobados(raiz->derecho);
    }
}

// 13. Mostrar Reprobados (Nota < 7.0)
void mostrarReprobados(Nodo* raiz) {
    if (raiz != nullptr) {
        mostrarReprobados(raiz->izquierdo);
        if (raiz->estudiante.notaFinal < 7.0) {
            imprimirEstudiante(raiz->estudiante);
        }
        mostrarReprobados(raiz->derecho);
    }
}

// --- MENU OBLIGATORIO Y VALIDACIONES ---
void menu() {
    Nodo* raiz = nullptr;
    int opcion;
    do {
        cout << "\n=============================================\n";
        cout << "   SISTEMA ACADEMICO UTA - GESTION DE ABB\n";
        cout << "=============================================\n";
        cout << "1. Insertar estudiante\n";
        cout << "2. Buscar estudiante por cedula\n";
        cout << "3. Eliminar estudiante\n";
        cout << "4. Recorrido Inorden\n";
        cout << "5. Recorrido Preorden\n";
        cout << "6. Recorrido Postorden\n";
        cout << "7. Recorrido por niveles BFS\n";
        cout << "8. Contar estudiantes\n";
        cout << "9. Calcular altura del arbol\n";
        cout << "10. Mostrar estudiante con mayor nota\n";
        cout << "11. Mostrar estudiante con menor nota\n";
        cout << "12. Mostrar estudiantes aprobados\n";
        cout << "13. Mostrar estudiantes reprobados\n";
        cout << "14. Salir\n";
        cout << "Seleccione una opcion (1-14): ";
        
        while (!(cin >> opcion)) { // Validacion de entrada de datos numericos
            cout << "Por favor, ingrese una opcion valida numerica: ";
            cin.clear();
            cin.ignore(123, '\n');
        }

        switch (opcion) {
            case 1: {
                Estudiante est;
                cout << "Ingrese cedula: "; cin >> est.cedula;
                cout << "Ingrese apellidos: "; cin.ignore(); getline(cin, est.apellidos);
                cout << "Ingrese nombres: "; getline(cin, est.nombres);
                cout << "Ingrese nota final: "; cin >> est.notaFinal;
                cout << "Ingrese carrera: "; cin.ignore(); getline(cin, est.carrera);
                cout << "Ingrese nivel: "; cin >> est.nivel;
                raiz = insertarEstudiante(raiz, est);
                cout << "\nEstudiante insertado con exito.\n";
                break;
            }
            case 2: {
                string ced;
                cout << "Ingrese cedula a buscar: "; cin >> ced;
                Nodo* busqueda = buscarEstudiante(raiz, ced);
                if (busqueda != nullptr) {
                    cout << "\nEstudiante encontrado:\n";
                    imprimirEstudiante(busqueda->estudiante);
                } else {
                    cout << "\nEstudiante no registrado.\n";
                }
                break;
            }
            case 3: {
                string ced;
                cout << "Ingrese cedula del estudiante a eliminar: "; cin >> ced;
                if (buscarEstudiante(raiz, ced) != nullptr) {
                    raiz = eliminarEstudiante(raiz, ced);
                    cout << "\nEstudiante eliminado correctamente.\n";
                } else {
                    cout << "\nNo se encontro el estudiante con esa cedula.\n";
                }
                break;
            }
            case 4:
                cout << "\n--- RECORRIDO INORDEN ---\n";
                recorridoInorden(raiz);
                break;
            case 5:
                cout << "\n--- RECORRIDO PREORDEN ---\n";
                recorridoPreorden(raiz);
                break;
            case 6:
                cout << "\n--- RECORRIDO POSTORDEN ---\n";
                recorridoPostorden(raiz);
                break;
            case 7:
                cout << "\n--- RECORRIDO POR NIVELES (BFS) ---\n";
                recorridoPorNiveles(raiz);
                break;
            case 8:
                cout << "\nTotal de estudiantes en el sistema: " << contarNodos(raiz) << "\n";
                break;
            case 9:
                cout << "\nAltura del arbol binario: " << calcularAltura(raiz) << "\n";
                break;
            case 10: {
                Nodo* mayor = nullptr;
                buscarNotaMayor(raiz, mayor);
                if (mayor != nullptr) {
                    cout << "\nEstudiante con mayor nota:\n";
                    imprimirEstudiante(mayor->estudiante);
                } else cout << "\nArbol vacio.\n";
                break;
            }
            case 11: {
                Nodo* menor = nullptr;
                buscarNotaMenor(raiz, menor);
                if (menor != nullptr) {
                    cout << "\nEstudiante con menor nota:\n";
                    imprimirEstudiante(menor->estudiante);
                } else cout << "\nArbol vacio.\n";
                break;
            }
            case 12:
                cout << "\n--- ESTUDIANTES APROBADOS (>= 7.0) ---\n";
                mostrarAprobados(raiz);
                break;
            case 13:
                cout << "\n--- ESTUDIANTES REPROBADOS (< 7.0) ---\n";
                mostrarReprobados(raiz);
                break;
            case 14:
                cout << "\nSaliendo del sistema académico de la UTA. ¡Exitos!\n";
                break;
            default:
                cout << "\nOpcion incorrecta. Intente de nuevo.\n";
        }
    } while (opcion != 14);
}

int main() {
    menu();
    return 0;
}