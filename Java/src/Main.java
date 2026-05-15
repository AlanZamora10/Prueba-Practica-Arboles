

import java.util.Scanner;

public class Main {
    public static void main(String[] args) {
        ArbolEstudiantes arbol = new ArbolEstudiantes();
        Scanner sc = new Scanner(System.in);
        int opcion;

        do {
            System.out.println("\n=============================================");
            System.out.println("   SISTEMA ACADEMICO UTA                       ");
            System.out.println("=============================================");
            System.out.println("1. Insertar estudiante");
            System.out.println("2. Buscar estudiante por cédula");
            System.out.println("3. Eliminar estudiante");
            System.out.println("4. Recorrido Inorden");
            System.out.println("5. Recorrido Preorden");
            System.out.println("6. Recorrido Postorden");
            System.out.println("7. Recorrido por niveles BFS");
            System.out.println("8. Contar estudiantes");
            System.out.println("9. Calcular altura del árbol");
            System.out.println("10. Mostrar estudiante con mayor nota");
            System.out.println("11. Mostrar estudiante con menor nota");
            System.out.println("12. Mostrar estudiantes aprobados");
            System.out.println("13. Mostrar estudiantes reprobados");
            System.out.println("14. Salir");
            System.out.print("Seleccione opción: ");

            while (!sc.hasNextInt()) {
                System.out.print("Entrada inválida. Ingrese un número: ");
                sc.next();
            }
            opcion = sc.nextInt();
            sc.nextLine(); // Limpiar buffer

            switch (opcion) {
                case 1:
                    System.out.print("Cédula: "); String ced = sc.nextLine();
                    System.out.print("Apellidos: "); String ape = sc.nextLine();
                    System.out.print("Nombres: "); String nom = sc.nextLine();
                    System.out.print("Nota Final: "); double nota = sc.nextDouble();
                    sc.nextLine();
                    System.out.print("Carrera: "); String car = sc.nextLine();
                    System.out.print("Nivel: "); int niv = sc.nextInt();
                    arbol.insertarEstudiante(new Estudiante(ced, ape, nom, nota, car, niv));
                    break;
                case 2:
                    System.out.print("Cédula a buscar: "); String c = sc.nextLine();
                    Estudiante est = arbol.buscarEstudiante(c);
                    System.out.println(est != null ? "\nEncontrado:\n" + est : "\nNo registrado.");
                    break;
                case 3:
                    System.out.print("Cédula a eliminar: "); String elim = sc.nextLine();
                    arbol.eliminarEstudiante(elim);
                    System.out.println("\nProceso de eliminación ejecutado.");
                    break;
                case 4:
                    System.out.println("\n--- INORDEN ---");
                    arbol.recorridoInorden(arbol.getRaiz());
                    break;
                case 5:
                    System.out.println("\n--- PREORDEN ---");
                    arbol.recorridoPreorden(arbol.getRaiz());
                    break;
                case 6:
                    System.out.println("\n--- POSTORDEN ---");
                    arbol.recorridoPostorden(arbol.getRaiz());
                    break;
                case 7:
                    System.out.println("\n--- NIVELES (BFS) ---");
                    arbol.recorridoPorNiveles();
                    break;
                case 8:
                    System.out.println("\nTotal Alumnos: " + arbol.contarNodos(arbol.getRaiz()));
                    break;
                case 9:
                    System.out.println("\nAltura del árbol: " + arbol.calcularAltura(arbol.getRaiz()));
                    break;
                case 10:
                    Estudiante m = arbol.buscarNotaMayor(arbol.getRaiz());
                    System.out.println(m != null ? "\nMayor Nota: " + m : "\nÁrbol vacío.");
                    break;
                case 11:
                    Estudiante mn = arbol.buscarNotaMenor(arbol.getRaiz());
                    System.out.println(mn != null ? "\nMenor Nota: " + mn : "\nÁrbol vacío.");
                    break;
                case 12:
                    System.out.println("\n--- APROBADOS ---");
                    arbol.mostrarAprobados(arbol.getRaiz());
                    break;
                case 13:
                    System.out.println("\n--- REPROBADOS ---");
                    arbol.mostrarReprobados(arbol.getRaiz());
                    break;
                case 14:
                    System.out.println("\nCerrando aplicación Java...");
                    break;
                default:
                    System.out.println("\nOpción inválida.");
            }
        } while (opcion != 14);
        sc.close();
    }
}