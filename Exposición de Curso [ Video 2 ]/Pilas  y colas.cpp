#include <iostream>
#include <string>
#include <limits>
#include <queue>
#include <stack>
#include <vector>
#include <algorithm>
using namespace std;

struct Fecha {
    int dia, mes, anio;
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

struct Turno {
    int indice;
    int prioridad;
    int orden;
};

struct Comparar {
    bool operator()(const Turno &a, const Turno &b) {
        if (a.prioridad != b.prioridad)
            return a.prioridad < b.prioridad;

        return a.orden > b.orden;
    }
};

const int MAX_PACIENTES = 100;

int obtenerPrioridad(string prioridad) {
    if (prioridad == "alta") return 3;
    if (prioridad == "media") return 2;
    if (prioridad == "baja") return 1;
    return 0;
}

void insertarFIFO(queue<int> &q, int indice) {
    vector<int> v;

    while (!q.empty()) {
        v.push_back(q.front());
        q.pop();
    }

    v.push_back(indice);
    sort(v.begin(), v.end());

    for (int x : v)
        q.push(x);
}

void eliminarFIFO(queue<int> &q, int indice) {
    int n = q.size();

    for (int i = 0; i < n; i++) {
        int actual = q.front();
        q.pop();

        if (actual != indice)
            q.push(actual);
    }
}

void registrarPaciente(
    Paciente pacientes[],
    bool atendidos[],
    int &cantidad,
    queue<int> &colaFIFO,
    priority_queue<Turno, vector<Turno>, Comparar> &colaPrioridad,
    int &orden
) {
    if (cantidad >= MAX_PACIENTES) {
        cout << "\nYa no se pueden registrar mas pacientes.\n";
        return;
    }

    Paciente nuevo;

    cout << "\nCodigo: ";
    cin >> nuevo.codigo;

    for (int i = 0; i < cantidad; i++) {
        if (pacientes[i].codigo == nuevo.codigo) {
            cout << "Error: el codigo ya existe.\n";
            return;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Nombre completo: ";
    getline(cin, nuevo.nombre);

    cout << "Edad: ";
    cin >> nuevo.edad;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Motivo de consulta: ";
    getline(cin, nuevo.motivo);

    cout << "Prioridad (alta/media/baja): ";
    getline(cin, nuevo.prioridad);

    int nivel = obtenerPrioridad(nuevo.prioridad);

    if (nivel == 0) {
        cout << "Prioridad no valida.\n";
        return;
    }

    cout << "Dia de registro: ";
    cin >> nuevo.fecha.dia;

    cout << "Mes de registro: ";
    cin >> nuevo.fecha.mes;

    cout << "Anio de registro: ";
    cin >> nuevo.fecha.anio;

    pacientes[cantidad] = nuevo;
    atendidos[cantidad] = false;

    // Incorporar a la cola FIFO
    colaFIFO.push(cantidad);

    // Incorporar a la cola de prioridad
    colaPrioridad.push({cantidad, nivel, orden++});

    cantidad++;

    cout << "\nPaciente registrado correctamente.\n";
}

void mostrarPacientes(
    const Paciente pacientes[],
    const bool atendidos[],
    int cantidad
) {
    if (cantidad == 0) {
        cout << "\nNo hay pacientes registrados.\n";
        return;
    }

    for (int i = 0; i < cantidad; i++) {
        cout << "\nPaciente " << i + 1 << endl;
        cout << "Codigo: " << pacientes[i].codigo << endl;
        cout << "Nombre: " << pacientes[i].nombre << endl;
        cout << "Edad: " << pacientes[i].edad << endl;
        cout << "Motivo: " << pacientes[i].motivo << endl;
        cout << "Prioridad: " << pacientes[i].prioridad << endl;

        cout << "Fecha: "
             << pacientes[i].fecha.dia << "/"
             << pacientes[i].fecha.mes << "/"
             << pacientes[i].fecha.anio << endl;

        cout << "Estado: "
             << (atendidos[i] ? "Atendido" : "Pendiente") << endl;

        cout << "-----------------------------\n";
    }
}

void buscarPaciente(Paciente pacientes[],const bool atendidos[],int cantidad) {
    int codigo;
    bool encontrado = false;

    cout << "\nIngrese el codigo del paciente: ";
    cin >> codigo;

    for (int i = 0; i < cantidad; i++) {
        if (pacientes[i].codigo == codigo) {
            cout << "\nNombre: " << pacientes[i].nombre << endl;
            cout << "Edad: " << pacientes[i].edad << endl;
            cout << "Motivo: " << pacientes[i].motivo << endl;
            cout << "Prioridad: " << pacientes[i].prioridad << endl;
            cout << "Fecha de registro: "
                 << pacientes[i].fecha.dia << "/"
                 << pacientes[i].fecha.mes << "/"
                 << pacientes[i].fecha.anio << endl;

            cout << "Estado: "
                 << (atendidos[i] ? "Atendido" : "Pendiente") << endl;

            encontrado = true;
            break;
        }
    }

    if (!encontrado)
        cout << "No se encontro el paciente.\n";
}

void cantidadPacientes(int cantidad) {
    cout << "\nTotal de pacientes registrados: "
         << cantidad << endl;
}

void mostrarFIFO(queue<int> q, Paciente pacientes[]) {
    if (q.empty()) {
        cout << "\nNo hay pacientes pendientes.\n";
        return;
    }

    cout << "\n===== ORDEN DE LLEGADA (FIFO) =====\n";

    while (!q.empty()) {
        int i = q.front();
        q.pop();

        cout << pacientes[i].nombre
             << " - " << pacientes[i].prioridad << endl;
    }
}

void mostrarPrioridad(
    priority_queue<Turno, vector<Turno>, Comparar> q,
    Paciente pacientes[]
) {
    if (q.empty()) {
        cout << "\nNo hay pacientes pendientes.\n";
        return;
    }

    cout << "\n===== ORDEN DE PRIORIDAD =====\n";

    while (!q.empty()) {
        int i = q.top().indice;
        q.pop();

        cout << pacientes[i].nombre
             << " - " << pacientes[i].prioridad << endl;
    }
}

void atenderPaciente(
    Paciente pacientes[],
    bool atendidos[],
    priority_queue<Turno, vector<Turno>, Comparar> &colaPrioridad,
    queue<int> &colaFIFO,
    stack<int> &historial
) {
    if (colaPrioridad.empty()) {
        cout << "\nNo hay pacientes pendientes.\n";
        return;
    }

    Turno turno = colaPrioridad.top();
    colaPrioridad.pop();

    int i = turno.indice;

    eliminarFIFO(colaFIFO, i);

    atendidos[i] = true;

    historial.push(i);

    cout << "\n===== PACIENTE EN ATENCION =====\n";
    cout << "Codigo: " << pacientes[i].codigo << endl;
    cout << "Nombre: " << pacientes[i].nombre << endl;
    cout << "Motivo: " << pacientes[i].motivo << endl;
    cout << "Prioridad: " << pacientes[i].prioridad << endl;

    cout << "\nPaciente atendido correctamente.\n";
}

void deshacerAtencion(
    Paciente pacientes[],
    bool atendidos[],
    stack<int> &historial,
    queue<int> &colaFIFO,
    priority_queue<Turno, vector<Turno>, Comparar> &colaPrioridad
) {
    if (historial.empty()) {
        cout << "\nNo hay atenciones para deshacer.\n";
        return;
    }

    int i = historial.top();
    historial.pop();

    atendidos[i] = false;

    insertarFIFO(colaFIFO, i);

    colaPrioridad.push({
        i,
        obtenerPrioridad(pacientes[i].prioridad),
        i
    });

    cout << "\nSe deshizo la ultima atencion.\n";
    cout << "Paciente: " << pacientes[i].nombre << endl;
    cout << "Volvio a la lista de espera.\n";
}
int main() {
    Paciente pacientes[MAX_PACIENTES];

    bool atendidos[MAX_PACIENTES] = {};

    queue<int> colaFIFO;

    priority_queue<Turno, vector<Turno>, Comparar> colaPrioridad;

    stack<int> historial;

    int cantidad = 0;
    int orden = 0;
    int opcion;

    do {
        cout << "\n SISTEMA DE ATENCION HOSPITALARIA \n";
        cout << "1. Registrar paciente\n";
        cout << "2. Mostrar pacientes registrados\n";
        cout << "3. Buscar paciente\n";
        cout << "4. Cantidad de pacientes\n";
        cout << "5. Atender paciente por prioridad\n";
        cout << "6. Mostrar orden de llegada (FIFO)\n";
        cout << "7. Mostrar orden de prioridad\n";
        cout << "8. Deshacer ultima atencion (PILA)\n";
        cout << "9. Salir\n";

        cout << "\nSeleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                registrarPaciente(
                    pacientes, atendidos, cantidad,
                    colaFIFO, colaPrioridad, orden
                );
                break;

            case 2:
                mostrarPacientes(pacientes, atendidos, cantidad);
                break;

            case 3:
                buscarPaciente(pacientes, atendidos, cantidad);
                break;

            case 4:
                cantidadPacientes(cantidad);
                break;

            case 5:
                atenderPaciente(
                    pacientes, atendidos,
                    colaPrioridad, colaFIFO, historial
                );
                break;

            case 6:
                mostrarFIFO(colaFIFO, pacientes);
                break;

            case 7:
                mostrarPrioridad(colaPrioridad, pacientes);
                break;

            case 8:
                deshacerAtencion(
                    pacientes, atendidos, historial,
                    colaFIFO, colaPrioridad
                );
                break;

            case 9:
                cout << "\nSaliendo del sistema...\n";
                break;

            default:
                cout << "\nOpcion no valida.\n";
        }

    } while (opcion != 9);

    return 0;
}