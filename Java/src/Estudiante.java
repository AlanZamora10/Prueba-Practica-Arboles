

public class Estudiante {
    private String cedula;
    private String apellidos;
    private String nombres;
    private double notaFinal;
    private String carrera;
    private int nivel;

    public Estudiante(String cedula, String apellidos, String nombres, double notaFinal, String carrera, int nivel) {
        this.cedula = cedula;
        this.apellidos = apellidos;
        this.nombres = nombres;
        this.notaFinal = notaFinal;
        this.carrera = carrera;
        this.nivel = nivel;
    }

    // Getters y Setters
    public String getCedula() { return cedula; }
    public String getApellidos() { return apellidos; }
    public String getNombres() { return nombres; }
    public double getNotaFinal() { return notaFinal; }
    public String getCarrera() { return carrera; }
    public int getNivel() { return nivel; }

    @Override
    public String toString() {
        return "Cédula: " + cedula + " | " + apellidos + " " + nombres + " | Nota: " + notaFinal + " | Carr: " + carrera + " | Niv: " + nivel;
    }
}