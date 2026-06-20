#include <iostream>
#include <limits>
#include "inventario.h"

using namespace std;

// ----------------------------------------------------------------
// Función auxiliar: limpia el buffer de entrada tras leer con cin
// ----------------------------------------------------------------
void limpiarBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ----------------------------------------------------------------
// Verifica si un código ya existe en el inventario
// ----------------------------------------------------------------
bool existeCodigo(const Videojuego inventario[], int cantidadRegistrados, int codigo) {
    for (int i = 0; i < cantidadRegistrados; i++) {
        if (inventario[i].codigo == codigo) {
            return true;
        }
    }
    return false;
}

// ----------------------------------------------------------------
// Busca un videojuego por código. Retorna el índice si lo encuentra,
// o -1 si no existe.
// ----------------------------------------------------------------
int buscarPorCodigo(const Videojuego inventario[], int cantidadRegistrados, int codigo) {
    int indiceEncontrado = -1;
    for (int i = 0; i < cantidadRegistrados; i++) {
        if (inventario[i].codigo == codigo) {
            indiceEncontrado = i;
        }
    }
    return indiceEncontrado;
}

// ----------------------------------------------------------------
// 1. Registrar videojuego
// ----------------------------------------------------------------
void registrarVideojuego(Videojuego inventario[], int &cantidadRegistrados) {
    if (cantidadRegistrados >= MAX_VIDEOJUEGOS) {
        cout << "\nNo se pueden registrar mas videojuegos. Inventario lleno.\n";
        return;
    }

    Videojuego nuevo;

    cout << "\n--- Registrar Videojuego ---\n";

    cout << "Codigo: ";
    cin >> nuevo.codigo;

    if (cin.fail()) {
        limpiarBuffer();
        cout << "Codigo invalido.\n";
        return;
    }

    // No permitir códigos repetidos
    if (existeCodigo(inventario, cantidadRegistrados, nuevo.codigo)) {
        cout << "Ya existe un videojuego con ese codigo. Registro cancelado.\n";
        return;
    }

    limpiarBuffer();

    cout << "Nombre: ";
    getline(cin, nuevo.nombre);

    cout << "Precio: ";
    cin >> nuevo.precio;
    if (cin.fail() || nuevo.precio < 0) {
        limpiarBuffer();
        cout << "Precio invalido.\n";
        return;
    }

    cout << "Cantidad disponible: ";
    cin >> nuevo.cantidad;
    if (cin.fail() || nuevo.cantidad < 0) {
        limpiarBuffer();
        cout << "Cantidad invalida.\n";
        return;
    }
    limpiarBuffer();

    inventario[cantidadRegistrados] = nuevo;
    cantidadRegistrados++;

    cout << "Videojuego registrado correctamente.\n";
}

// ----------------------------------------------------------------
// 2. Mostrar inventario
// ----------------------------------------------------------------
void mostrarInventario(const Videojuego inventario[], int cantidadRegistrados) {
    cout << "\n--- Inventario de Videojuegos ---\n";

    if (cantidadRegistrados == 0) {
        cout << "No hay videojuegos registrados.\n";
        return;
    }

    cout << left;
    cout.width(10); cout << "Codigo";
    cout.width(25); cout << "Nombre";
    cout.width(12); cout << "Precio";
    cout.width(12); cout << "Cantidad";
    cout << "\n";

    for (int i = 0; i < cantidadRegistrados; i++) {
        cout.width(10); cout << inventario[i].codigo;
        cout.width(25); cout << inventario[i].nombre;
        cout.width(12); cout << inventario[i].precio;
        cout.width(12); cout << inventario[i].cantidad;
        cout << "\n";
    }
}

// ----------------------------------------------------------------
// 3. Buscar videojuego (por código)
// ----------------------------------------------------------------
void buscarVideojuego(const Videojuego inventario[], int cantidadRegistrados) {
    int codigo;
    cout << "\n--- Buscar Videojuego ---\n";
    cout << "Ingrese el codigo a buscar: ";
    cin >> codigo;

    if (cin.fail()) {
        limpiarBuffer();
        cout << "Codigo invalido.\n";
        return;
    }
    limpiarBuffer();

    int indice = buscarPorCodigo(inventario, cantidadRegistrados, codigo);

    if (indice == -1) {
        cout << "No se encontro ningun videojuego con el codigo " << codigo << ".\n";
    } else {
        cout << "\nVideojuego encontrado:\n";
        cout << "Codigo: " << inventario[indice].codigo << "\n";
        cout << "Nombre: " << inventario[indice].nombre << "\n";
        cout << "Precio: " << inventario[indice].precio << "\n";
        cout << "Cantidad disponible: " << inventario[indice].cantidad << "\n";
    }
}

// ----------------------------------------------------------------
// 4. Registrar venta
// ----------------------------------------------------------------
void registrarVenta(Videojuego inventario[], int cantidadRegistrados) {
    int codigo, cantidadVender;

    cout << "\n--- Registrar Venta ---\n";

    if (cantidadRegistrados == 0) {
        cout << "No hay videojuegos registrados para vender.\n";
        return;
    }

    cout << "Codigo del videojuego: ";
    cin >> codigo;
    if (cin.fail()) {
        limpiarBuffer();
        cout << "Codigo invalido.\n";
        return;
    }

    int indice = buscarPorCodigo(inventario, cantidadRegistrados, codigo);

    if (indice == -1) {
        cout << "No existe un videojuego con ese codigo.\n";
        limpiarBuffer();
        return;
    }

    cout << "Cantidad a vender: ";
    cin >> cantidadVender;
    if (cin.fail() || cantidadVender <= 0) {
        limpiarBuffer();
        cout << "Cantidad invalida.\n";
        return;
    }
    limpiarBuffer();

    if (cantidadVender > inventario[indice].cantidad) {
        cout << "No hay suficientes unidades disponibles. ";
        cout << "Existencia actual: " << inventario[indice].cantidad << "\n";
    } else {
        inventario[indice].cantidad -= cantidadVender;
        cout << "Venta registrada con exito.\n";
        cout << "Nueva existencia de \"" << inventario[indice].nombre << "\": "
             << inventario[indice].cantidad << "\n";
    }
}

// ----------------------------------------------------------------
// 5. Reabastecer inventario
// ----------------------------------------------------------------
void reabastecerInventario(Videojuego inventario[], int cantidadRegistrados) {
    int codigo, cantidadAgregar;

    cout << "\n--- Reabastecer Inventario ---\n";

    if (cantidadRegistrados == 0) {
        cout << "No hay videojuegos registrados.\n";
        return;
    }

    cout << "Codigo del videojuego: ";
    cin >> codigo;
    if (cin.fail()) {
        limpiarBuffer();
        cout << "Codigo invalido.\n";
        return;
    }

    int indice = buscarPorCodigo(inventario, cantidadRegistrados, codigo);

    if (indice == -1) {
        cout << "No existe un videojuego con ese codigo.\n";
        limpiarBuffer();
        return;
    }

    cout << "Cantidad a agregar: ";
    cin >> cantidadAgregar;
    if (cin.fail() || cantidadAgregar <= 0) {
        limpiarBuffer();
        cout << "Cantidad invalida.\n";
        return;
    }
    limpiarBuffer();

    inventario[indice].cantidad += cantidadAgregar;
    cout << "Inventario actualizado con exito.\n";
    cout << "Nueva existencia de \"" << inventario[indice].nombre << "\": "
         << inventario[indice].cantidad << "\n";
}

// ----------------------------------------------------------------
// 6. Mostrar estadísticas
// ----------------------------------------------------------------
void mostrarEstadisticas(const Videojuego inventario[], int cantidadRegistrados) {
    cout << "\n--- Estadisticas del Inventario ---\n";

    if (cantidadRegistrados == 0) {
        cout << "No hay videojuegos registrados.\n";
        return;
    }

    int totalUnidades = 0;
    int indiceMayorExistencia = 0;

    for (int i = 0; i < cantidadRegistrados; i++) {
        totalUnidades += inventario[i].cantidad;

        if (inventario[i].cantidad > inventario[indiceMayorExistencia].cantidad) {
            indiceMayorExistencia = i;
        }
    }

    cout << "Cantidad total de videojuegos registrados: " << cantidadRegistrados << "\n";
    cout << "Cantidad total de unidades en inventario: " << totalUnidades << "\n";
    cout << "Videojuego con mayor existencia: "
         << inventario[indiceMayorExistencia].nombre
         << " (Codigo: " << inventario[indiceMayorExistencia].codigo
         << ", Unidades: " << inventario[indiceMayorExistencia].cantidad << ")\n";
}