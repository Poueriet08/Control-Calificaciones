#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

class Computadora {
private:
    string codigo;
    string marca;
    int memoriaRAM;
    bool disponible;
    bool danada;

public:
    Computadora(string cod, string mar, int ram)
        : codigo(cod), marca(mar), memoriaRAM(1), disponible(true), danada(false) {
        setMemoriaRAM(ram);
    }

    string getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDanada() const { return danada; }

    void setCodigo(string cod) { codigo = cod; }
    void setMarca(string mar) { marca = mar; }

    bool setMemoriaRAM(int ram) {
        if (ram <= 0) {
            cout << "Error: la RAM debe ser mayor que cero.\n";
            return false;
        }
        memoriaRAM = ram;
        return true;
    }

    void asignar() {
        if (danada) {
            cout << "No se puede asignar: el equipo " << codigo << " esta danado.\n";
        }
        else if (!disponible) {
            cout << "No se puede asignar: el equipo " << codigo << " ya esta ocupado.\n";
        }
        else {
            disponible = false;
            cout << "Equipo " << codigo << " asignado correctamente.\n";
        }
    }

    void liberar() {
        if (disponible) {
            cout << "No se puede liberar: el equipo " << codigo << " no esta ocupado.\n";
        }
        else {
            disponible = true;
            cout << "Equipo " << codigo << " liberado correctamente.\n";
        }
    }

    void reportarDano() {
        if (danada) {
            cout << "El equipo " << codigo << " ya estaba reportado como danado.\n";
        }
        else {
            danada = true;
            cout << "Dano reportado en el equipo " << codigo << ".\n";
        }
    }

    void reparar() {
        if (!danada) {
            cout << "No se puede reparar: el equipo " << codigo << " no esta danado.\n";
        }
        else {
            danada = false;
            cout << "Equipo " << codigo << " reparado correctamente.\n";
        }
    }

    void mostrarInformacion() const {
        cout << "Codigo: " << codigo
            << " | Marca: " << marca
            << " | RAM: " << memoriaRAM << " GB"
            << " | Uso: " << (disponible ? "Disponible" : "Ocupado")
            << " | Estado: " << (danada ? "Danado" : "Sin danos") << "\n";
    }
};

string leerTexto(const string& mensaje) {
    string texto;
    while (true) {
        cout << mensaje;
        if (!getline(cin, texto)) exit(0);
        size_t inicio = texto.find_first_not_of(" \t\r");
        if (inicio != string::npos) {
            size_t fin = texto.find_last_not_of(" \t\r");
            return texto.substr(inicio, fin - inicio + 1);
        }
        cout << "Error: este dato no puede quedar vacio.\n";
    }
}

int leerEntero(const string& mensaje) {
    while (true) {
        string texto = leerTexto(mensaje);
        size_t desde = (texto[0] == '-') ? 1 : 0;
        if (texto.size() > desde && texto.size() <= 9 &&
            texto.find_first_not_of("0123456789", desde) == string::npos) {
            return stoi(texto);
        }
        cout << "Error: escriba un numero entero.\n";
    }
}

int buscarEquipo(const vector<Computadora>& equipos, const string& codigo) {
    for (size_t i = 0; i < equipos.size(); i++) {
        if (equipos[i].getCodigo() == codigo) return static_cast<int>(i);
    }
    return -1;
}

void registrarEquipo(vector<Computadora>& equipos) {
    string codigo = leerTexto("Codigo: ");
    while (buscarEquipo(equipos, codigo) != -1) {
        cout << "Error: ya existe un equipo con ese codigo.\n";
        codigo = leerTexto("Codigo: ");
    }
    string marca = leerTexto("Marca: ");
    int ram = leerEntero("Memoria RAM (GB): ");
    while (ram <= 0) {
        cout << "Error: la RAM debe ser mayor que cero.\n";
        ram = leerEntero("Memoria RAM (GB): ");
    }
    equipos.push_back(Computadora(codigo, marca, ram));
    cout << "Equipo registrado.\n";
}

void mostrarTodos(const vector<Computadora>& equipos) {
    cout << "\n--- Lista de equipos ---\n";
    for (const Computadora& equipo : equipos) {
        equipo.mostrarInformacion();
    }
}

void menuEquipo(Computadora& equipo) {
    int opcion;
    do {
        cout << "\n--- Equipo " << equipo.getCodigo() << " ---\n"
            << "1. Asignar\n"
            << "2. Liberar\n"
            << "3. Reportar dano\n"
            << "4. Reparar\n"
            << "5. Mostrar informacion\n"
            << "6. Cambiar marca y RAM\n"
            << "0. Volver\n";
        opcion = leerEntero("Opcion: ");

        switch (opcion) {
        case 1: equipo.asignar(); break;
        case 2: equipo.liberar(); break;
        case 3: equipo.reportarDano(); break;
        case 4: equipo.reparar(); break;
        case 5: equipo.mostrarInformacion(); break;
        case 6:
            equipo.setMarca(leerTexto("Nueva marca: "));
            if (equipo.setMemoriaRAM(leerEntero("Nueva RAM (GB): "))) {
                cout << "Datos actualizados.\n";
            }
            break;
        case 0: break;
        default: cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);
}

int main() {
    vector<Computadora> equipos;

    cout << "=== LABORATORIO DE INFORMATICA - LOS SABIOS ===\n";
    int cantidad = leerEntero("Cuantos equipos va a registrar (minimo 3)? ");
    while (cantidad < 3) {
        cout << "Error: debe registrar al menos 3 equipos.\n";
        cantidad = leerEntero("Cuantos equipos va a registrar (minimo 3)? ");
    }

    for (int i = 0; i < cantidad; i++) {
        cout << "\nEquipo " << i + 1 << "\n";
        registrarEquipo(equipos);
    }

    int opcion;
    do {
        cout << "\n=== MENU PRINCIPAL ===\n"
            << "1. Elegir un equipo\n"
            << "2. Mostrar todos los equipos\n"
            << "0. Salir\n";
        opcion = leerEntero("Opcion: ");

        if (opcion == 1) {
            int pos = buscarEquipo(equipos, leerTexto("Codigo del equipo: "));
            if (pos == -1) {
                cout << "No existe un equipo con ese codigo.\n";
            }
            else {
                menuEquipo(equipos[pos]);
            }
        }
        else if (opcion == 2) {
            mostrarTodos(equipos);
        }
        else if (opcion != 0) {
            cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);

    cout << "Programa finalizado.\n";
    return 0;
}