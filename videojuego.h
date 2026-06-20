#ifndef VIDEOJUEGO_H
#define VIDEOJUEGO_H

#include <string>

// Capacidad máxima del arreglo de videojuegos
const int MAX_VIDEOJUEGOS = 100;

// Estructura que representa un videojuego del inventario
struct Videojuego {
    int codigo;
    std::string nombre;
    double precio;
    int cantidad;
};

#endif