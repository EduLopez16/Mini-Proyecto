#ifndef INVENTARIO_H
#define INVENTARIO_H

#include "videojuego.h"

// Registrar un nuevo videojuego en el arreglo
void registrarVideojuego(Videojuego inventario[], int &cantidadRegistrados);

// Mostrar todos los videojuegos registrados
void mostrarInventario(const Videojuego inventario[], int cantidadRegistrados);

// Buscar un videojuego por código. Devuelve el índice o -1 si no existe
int buscarPorCodigo(const Videojuego inventario[], int cantidadRegistrados, int codigo);

// Mostrar la información de un videojuego (usado por la opción "Buscar")
void buscarVideojuego(const Videojuego inventario[], int cantidadRegistrados);

// Registrar la venta de unidades de un videojuego existente
void registrarVenta(Videojuego inventario[], int cantidadRegistrados);

// Reabastecer (aumentar) las existencias de un videojuego existente
void reabastecerInventario(Videojuego inventario[], int cantidadRegistrados);

// Mostrar estadísticas generales del inventario
void mostrarEstadisticas(const Videojuego inventario[], int cantidadRegistrados);

// Verifica si un código ya existe en el inventario
bool existeCodigo(const Videojuego inventario[], int cantidadRegistrados, int codigo);

#endif