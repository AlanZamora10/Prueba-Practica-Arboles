

import java.util.LinkedList;
import java.util.Queue;

public class ArbolEstudiantes {
    private Nodo raiz;

    public ArbolEstudiantes() {
        this.raiz = null;
    }

    public Nodo getRaiz() { return raiz; }

    // 1. Insertar Estudiante
    public void insertarEstudiante(Estudiante est) {
        raiz = insertarRecursivo(raiz, est);
    }

    private Nodo insertarRecursivo(Nodo actual, Estudiante est) {
        if (actual == null) {
            return new Nodo(est);
        }
        if (est.getCedula().compareTo(actual.estudiante.getCedula()) < 0) {
            actual.izquierdo = insertarRecursivo(actual.izquierdo, est);
        } else if (est.getCedula().compareTo(actual.estudiante.getCedula()) > 0) {
            actual.derecho = insertarRecursivo(actual.derecho, est);
        } else {
            System.out.println("[Error] La cédula ya está registrada.");
        }
        return actual;
    }

    // 2. Buscar Estudiante por Cédula
    public Estudiante buscarEstudiante(String cedula) {
        Nodo resultado = buscarRecursivo(raiz, cedula);
        return (resultado != null) ? resultado.estudiante : null;
    }

    private Nodo buscarRecursivo(Nodo actual, String cedula) {
        if (actual == null || actual.estudiante.getCedula().equals(cedula)) {
            return actual;
        }
        if (cedula.compareTo(actual.estudiante.getCedula()) < 0) {
            return buscarRecursivo(actual.izquierdo, cedula);
        }
        return buscarRecursivo(actual.derecho, cedula);
    }

    // 3. Eliminar Estudiante
    public void eliminarEstudiante(String cedula) {
        raiz = eliminarRecursivo(raiz, cedula);
    }

    private Nodo eliminarRecursivo(Nodo actual, String cedula) {
        if (actual == null) return null;

        if (cedula.compareTo(actual.estudiante.getCedula()) < 0) {
            actual.izquierdo = eliminarRecursivo(actual.izquierdo, cedula);
        } else if (cedula.compareTo(actual.estudiante.getCedula()) > 0) {
            actual.derecho = eliminarRecursivo(actual.derecho, cedula);
        } else {
            if (actual.izquierdo == null) return actual.derecho;
            if (actual.derecho == null) return actual.izquierdo;

            actual.estudiante = encontrarMinimo(actual.derecho).estudiante;
            actual.derecho = eliminarRecursivo(actual.derecho, actual.estudiante.getCedula());
        }
        return actual;
    }

    private Nodo encontrarMinimo(Nodo actual) {
        while (actual.izquierdo != null) {
            actual = actual.izquierdo;
        }
        return actual;
    }

    // 4. Recorrido Inorden
    public void recorridoInorden(Nodo nodo) {
        if (nodo != null) {
            recorridoInorden(nodo.izquierdo);
            System.out.println(nodo.estudiante);
            recorridoInorden(nodo.derecho);
        }
    }

    // 5. Recorrido Preorden
    public void recorridoPreorden(Nodo nodo) {
        if (nodo != null) {
            System.out.println(nodo.estudiante);
            recorridoPreorden(nodo.izquierdo);
            recorridoPreorden(nodo.derecho);
        }
    }

    // 6. Recorrido Postorden
    public void recorridoPostorden(Nodo nodo) {
        if (nodo != null) {
            recorridoPostorden(nodo.izquierdo);
            recorridoPostorden(nodo.derecho);
            System.out.println(nodo.estudiante);
        }
    }

    // 7. Recorrido Por Niveles (BFS)
    public void recorridoPorNiveles() {
        if (raiz == null) return;
        Queue<Nodo> cola = new LinkedList<>();
        cola.add(raiz);

        while (!cola.isEmpty()) {
            Nodo actual = cola.poll();
            System.out.println(actual.estudiante);

            if (actual.izquierdo != null) cola.add(actual.izquierdo);
            if (actual.derecho != null) cola.add(actual.derecho);
        }
    }

    // 8. Contar Nodos
    public int contarNodos(Nodo nodo) {
        if (nodo == null) return 0;
        return 1 + contarNodos(nodo.izquierdo) + contarNodos(nodo.derecho);
    }

    // 9. Calcular Altura
    public int calcularAltura(Nodo nodo) {
        if (nodo == null) return -1;
        return 1 + Math.max(calcularAltura(nodo.izquierdo), calcularAltura(nodo.derecho));
    }

    // 10 y 11. Buscar Notas Extremas
    private Estudiante notaMayor = null;
    private Estudiante notaMenor = null;

    public Estudiante buscarNotaMayor(Nodo nodo) {
        notaMayor = null;
        evaluarNotaMayor(nodo);
        return notaMayor;
    }

    private void evaluarNotaMayor(Nodo nodo) {
        if (nodo == null) return;
        if (notaMayor == null || nodo.estudiante.getNotaFinal() > notaMayor.getNotaFinal()) {
            notaMayor = nodo.estudiante;
        }
        evaluarNotaMayor(nodo.izquierdo);
        evaluarNotaMayor(nodo.derecho);
    }

    public Estudiante buscarNotaMenor(Nodo nodo) {
        notaMenor = null;
        evaluarNotaMenor(nodo);
        return notaMenor;
    }

    private void evaluarNotaMenor(Nodo nodo) {
        if (nodo == null) return;
        if (notaMenor == null || nodo.estudiante.getNotaFinal() < notaMenor.getNotaFinal()) {
            notaMenor = nodo.estudiante;
        }
        evaluarNotaMenor(nodo.izquierdo);
        evaluarNotaMenor(nodo.derecho);
    }

    // 12. Mostrar Aprobados
    public void mostrarAprobados(Nodo nodo) {
        if (nodo != null) {
            mostrarAprobados(nodo.izquierdo);
            if (nodo.estudiante.getNotaFinal() >= 7.0) System.out.println(nodo.estudiante);
            mostrarAprobados(nodo.derecho);
        }
    }

    // 13. Mostrar Reprobados
    public void mostrarReprobados(Nodo nodo) {
        if (nodo != null) {
            mostrarReprobados(nodo.izquierdo);
            if (nodo.estudiante.getNotaFinal() < 7.0) System.out.println(nodo.estudiante);
            mostrarReprobados(nodo.derecho);
        }
    }
}