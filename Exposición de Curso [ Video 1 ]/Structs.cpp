#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Paciente {
    int codigo;
    string nombre;
    int edad;
    string motivo;
    string prioridad;
};

const int MAX_PACIENTES = 100;

void registrarPaciente(Paciente pacientes[], int &cantidad) {
    if (cantidad >= MAX_PACIENTES) {
        cout << "\nya no se pueden registrar mas pacientes.\n";
        return;
    }

    cout << "codigo: ";
    cin >> pacientes[cantidad].codigo;

    for (int i = 0; i < cantidad; i++) {
        if (pacientes[i].codigo == pacientes[cantidad].codigo) {
            cout << "error: el codigo ya existe en el registro.\n";
            return;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "nombre completo: ";
    getline(cin, pacientes[cantidad].nombre);

    cout << "edad: ";
    cin >> pacientes[cantidad].edad;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "motivo de consulta: ";
    getline(cin, pacientes[cantidad].motivo);

    cout << "prioridad (alta/media/baja): ";
    getline(cin, pacientes[cantidad].prioridad);

    cantidad++;

    cout << "\npaciente registrado correctamente.\n";
}

void mostrarPacientes(Paciente pacientes[], int cantidad) {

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
        cout << "-----------------------------\n";
    }
}

void buscarPaciente(Paciente pacientes[], int cantidad) {
    int codigo;
    bool encontrado = false;

    cout << "\ningrese el codigo del paciente: ";
    cin >> codigo;

    for (int i = 0; i < cantidad; i++) {
        if (pacientes[i].codigo == codigo) {
            cout << "nombre: " << pacientes[i].nombre << endl;
            cout << "edad: " << pacientes[i].edad << endl;
            cout << "motivo: " << pacientes[i].motivo << endl;
            cout << "prioridad: " << pacientes[i].prioridad << endl;

            encontrado = true;
            break;
        }
    }

    if (!encontrado) {
        cout << "no se encontro el paciente.\n";
    }
}

int main() {
    Paciente pacientes[MAX_PACIENTES];
    int cantidad = 0;
    int opcion;

    do {
        cout << " SISTEMA DE ATENCION HOSPITALARIA\n";
        cout << "1. registrar paciente\n";
        cout << "2. mostrar pacientes\n";
        cout << "3. buscar paciente\n";
        cout << "4. salir\n";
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
                cout << "\nsaliendo del sistema...\n";
                break;

            default:
                cout << "\nopcion no valida.\n";
        }

    } while (opcion != 4);

    return 0;
}