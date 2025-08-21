#include <iostream>
#include <string>
using namespace std;

const int MAX_EMPLEADOS = 50;
const int MAX_PROYECTOS = 20;
const int MAX_ASIGNACIONES = 100;

struct Empleado {
    int carnet;
    string nombre;
    int edad;
    string categoria;
    int salario;
    string direccion;
    string telefono;
    string correo;

    void mostrar() {
        cout << "Carnet: " << carnet << "\nNombre: " << nombre 
             << "\nEdad: " << edad << "\nCategoria: " << categoria
             << "\nSalario: " << salario << "\nDireccion: " << direccion
             << "\nTelefono: " << telefono << "\nCorreo: " << correo << endl;
    }
};

struct Proyecto {
    int codigo;
    string nombre;
    string fechaInicio;
    string fechaFin;

    void mostrar() {
        cout << "Codigo: " << codigo << "\nNombre: " << nombre 
             << "\nFecha Inicio: " << fechaInicio 
             << "\nFecha Fin: " << fechaFin << endl;
    }
};

struct Asignacion {
    int carnetEmpleado;
    int codigoProyecto;
    string fechaAsignacion;
};

struct Sistema {
    Empleado empleados[MAX_EMPLEADOS];
    Proyecto proyectos[MAX_PROYECTOS];
    Asignacion asignaciones[MAX_ASIGNACIONES];

    int numEmpleados = 0;
    int numProyectos = 0;
    int numAsignaciones = 0;

    // Crear empleado
    void agregarEmpleado(int carnet, string nombre, int edad, string categoria, 
                         int salario, string direccion, string telefono, string correo) {
        // Validaciones
        if (edad < 18) {
            cout << "Error: no se pueden contratar menores de edad.\n";
            return;
        }
        if (salario < 250000 || salario > 500000) {
            salario = 250000;
        }
        if (categoria != "Administrador" && categoria != "Operario" && categoria != "Peon") {
            cout << "Error: categoria invalida.\n";
            return;
        }
        for (int i = 0; i < numEmpleados; i++) {
            if (empleados[i].correo == correo) {
                cout << "Error: correo ya existe.\n";
                return;
            }
        }
        if (direccion == "") direccion = "San Jose";

        empleados[numEmpleados++] = {carnet, nombre, edad, categoria, salario, direccion, telefono, correo};
    }

    // Crear proyecto
    void agregarProyecto(int codigo, string nombre, string inicio, string fin) {
        for (int i = 0; i < numProyectos; i++) {
            if (proyectos[i].nombre == nombre) {
                cout << "Error: nombre de proyecto ya existe.\n";
                return;
            }
        }
        proyectos[numProyectos++] = {codigo, nombre, inicio, fin};
    }

    // Asignar empleado a proyecto
    void asignarEmpleado(int carnet, int codigo, string fecha) {
        // Revisar si ya existe la asignación
        for (int i = 0; i < numAsignaciones; i++) {
            if (asignaciones[i].carnetEmpleado == carnet && asignaciones[i].codigoProyecto == codigo) {
                cout << "Error: el empleado ya esta asignado a este proyecto.\n";
                return;
            }
        }
        asignaciones[numAsignaciones++] = {carnet, codigo, fecha};
    }

    // Listar empleados de un proyecto
    void listarEmpleadosDeProyecto(int codigo) {
        cout << "Empleados en el proyecto " << codigo << ":\n";
        for (int i = 0; i < numAsignaciones; i++) {
            if (asignaciones[i].codigoProyecto == codigo) {
                for (int j = 0; j < numEmpleados; j++) {
                    if (empleados[j].carnet == asignaciones[i].carnetEmpleado) {
                        empleados[j].mostrar();
                        cout << "-----------------\n";
                    }
                }
            }
        }
    }

    // Listar proyectos de un empleado
    void listarProyectosDeEmpleado(int carnet) {
        cout << "Proyectos del empleado " << carnet << ":\n";
        for (int i = 0; i < numAsignaciones; i++) {
            if (asignaciones[i].carnetEmpleado == carnet) {
                for (int j = 0; j < numProyectos; j++) {
                    if (proyectos[j].codigo == asignaciones[i].codigoProyecto) {
                        proyectos[j].mostrar();
                        cout << "-----------------\n";
                    }
                }
            }
        }
    }
};

// Programa principal
int main() {
    Sistema sistema;

    // Ejemplo de prueba
    sistema.agregarEmpleado(1, "Juan Perez", 25, "Operario", 300000, "", "88888888", "juan@mail.com");
    sistema.agregarProyecto(100, "Edificio A", "2025-01-01", "2025-12-31");
    sistema.asignarEmpleado(1, 100, "2025-08-20");

    sistema.listarEmpleadosDeProyecto(100);
    sistema.listarProyectosDeEmpleado(1);

    return 0;
}
