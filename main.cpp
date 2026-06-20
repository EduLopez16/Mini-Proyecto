#include <iostream>
#include "videojuego.h"
#include "inventario.h"

using namespace std;

// Muestra el menú de opciones en pantalla
void mostrarMenu() {
    cout << "\n========== MENU INVENTARIO DE VIDEOJUEGOS ==========\n";
    cout << "1. Registrar videojuego\n";
    cout << "2. Mostrar inventario\n";
    cout << "3. Buscar videojuego\n";
    cout << "4. Registrar venta\n";
    cout << "5. Reabastecer inventario\n";
    cout << "6. Mostrar estadisticas\n";
    cout << "7. Salir\n";
    cout << "=====================================================\n";
    cout << "Seleccione una opcion: ";
}

int main() {
    Videojuego inventario[MAX_VIDEOJUEGOS];
    int cantidadRegistrados = 0;
    int opcion;
    bool salir = false;

    do {
        mostrarMenu();
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nOpcion invalida. Intente de nuevo.\n";
            continue;
        }

        switch (opcion) {
            case 1:
                registrarVideojuego(inventario, cantidadRegistrados);
                break;
            case 2:
                mostrarInventario(inventario, cantidadRegistrados);
                break;
            case 3:
                buscarVideojuego(inventario, cantidadRegistrados);
                break;
            case 4:
                registrarVenta(inventario, cantidadRegistrados);
                break;
            case 5:
                reabastecerInventario(inventario, cantidadRegistrados);
                break;
            case 6:
                mostrarEstadisticas(inventario, cantidadRegistrados);
                break;
            case 7:
                salir = true;
                cout << "\nSaliendo del programa. Hasta pronto!\n";
                break;
            default:
                cout << "\nOpcion no valida. Por favor seleccione una opcion del 1 al 7.\n";
        }

    } while (!salir);

    return 0;
}