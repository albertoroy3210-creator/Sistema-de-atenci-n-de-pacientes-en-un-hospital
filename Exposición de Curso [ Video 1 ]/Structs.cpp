#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Fecha {
    int dia;
    int mes;
    int anio;
};

struct Paciente {
    int codigo;
    string nombre;
    int edad;
    string motivo;
    string prioridad;
    Fecha fecha;

    Paciente() {
        codigo = 0;
        nombre = "";
        edad = 0;
        motivo = "";
        prioridad = "";
        fecha = {0, 0, 0};
    }
};

const int MAX_PACIENTES = 100;

void registrarPaciente(Paciente pacientes[], int &cantidad) {

    if (cantidad >= MAX_PACIENTES) {
        cout << "\nya no se pueden registrar mas pacientes.\n";
        return;
    }

    Paciente nuevo;

    cout << "codigo: ";
    cin >> nuevo.codigo;

    for (int i = 0; i < cantidad; i++) {
        if (pacientes[i].codigo == nuevo.codigo) {
            cout << "error: el codigo ya existe en el registro.\n";
            return;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "nombre completo: ";
    getline(cin, nuevo.nombre);

    cout << "edad: ";
    cin >> nuevo.edad;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "motivo de consulta: ";
    getline(cin, nuevo.motivo);

    cout << "prioridad (alta/media/baja): ";
    getline(cin, nuevo.prioridad);

    cout << "dia de registro: ";
    cin >> nuevo.fecha.dia;

    cout << "mes de registro: ";
    cin >> nuevo.fecha.mes;

    cout << "anio de registro: ";
    cin >> nuevo.fecha.anio;

    pacientes[cantidad] = nuevo;

    cantidad++;

    cout << "\npaciente registrado correctamente.\n";
}

void mostrarPacientes(const Paciente pacientes[], int cantidad) {

    if (cantidad == 0) {
        cout << "no hay pacientes registrados.\n";
        return;
    }

    for (int i = 0; i < cantidad; i++) {
        cout << "\npaciente " << i + 1 << endl;
        cout << "codigo: " << pacientes[i].codigo << endl;
        cout << "nombre: " << pacientes[i].nombre << endl;
        cout << "edad: " << pacientes[i].edad << endl;
        cout << "motivo: " << pacientes[i].motivo << endl;
        cout << "prioridad: " << pacientes[i].prioridad << endl;

        cout << "fecha de registro: "
             << pacientes[i].fecha.dia << "/"
             << pacientes[i].fecha.mes << "/"
             << pacientes[i].fecha.anio << endl;

        cout << "-----------------------------\n";
    }
}

void buscarPaciente(Paciente pacientes[], int cantidad) {

    int codigo;
    bool encontrado = false;

    cout << "\ningrese el codigo del paciente: ";
    cin >> codigo;

    for (int i = 0; i < cantidad; i++) {

        const Paciente *p = &pacientes[i];

        if (p->codigo == codigo) {
            cout << "nombre: " << p->nombre << endl;
            cout << "edad: " << p->edad << endl;
            cout << "motivo: " << p->motivo << endl;
            cout << "prioridad: " << p->prioridad << endl;

            cout << "fecha de registro: "
                 << p->fecha.dia << "/"
                 << p->fecha.mes << "/"
                 << p->fecha.anio << endl;

            encontrado = true;
            break;
        }
    }

    if (!encontrado) {
        cout << "no se encontro el paciente.\n";
    }
}

void cantidadPacientes(int cantidad) {
    cout << "\ntotal de pacientes registrados: "
         << cantidad << endl;
}

int main() {

    Paciente pacientes[MAX_PACIENTES];

    int cantidad = 0;
    int opcion;

    do {
        cout << "\n SISTEMA DE ATENCION HOSPITALARIA\n";
        cout << "1. registrar paciente\n";
        cout << "2. mostrar pacientes\n";
        cout << "3. buscar paciente\n";
        cout << "4. cantidad de pacientes\n";
        cout << "5. salir\n";

        cout << "seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {

            case 1:
                registrarPaciente(pacientes, cantidad);
                break;

            case 2:
                mostrarPacientes(pacientes, cantidad);
                break;

            case 3:
                buscarPaciente(pacientes, cantidad);
                break;

            case 4:
                cantidadPacientes(cantidad);
                break;

            case 5:
                cout << "\nsaliendo del sistema...\n";
                break;

            default:
                cout << "\nopcion no valida.\n";
        }

    } while (opcion != 5);

    return 0;
}
