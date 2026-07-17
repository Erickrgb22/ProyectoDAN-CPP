#ifndef VENTAS_H
#define VENTAS_H

#include "utils.h"

// Módulo de ventas: CRUD sobre listas enlazadas anidadas (Sasociado → Sventa)
// con persistencia en ventas.txt

void agregarVenta(Sasociado *listaAsociados, Sasociado *vendedor, Sproducto *listaProductos);
void consultarVenta(Sasociado *vendedor, Sproducto *listaProductos);
void eliminarVenta(Sasociado *vendedor);
void mostrarVentasRango(Sasociado *vendedor, Sproducto *listaProductos);
void guardarVentas(Sasociado *listaAsociados);     // escribe todas las ventas a ventas.txt
void cargarVentas(Sasociado **listaAsociados);    // lee ventas.txt y vincula a cada asociado
void menuVentas(Sasociado **listaAsociados, Sproducto *listaProductos);
int siguienteNumOperacion(Sasociado *listaAsociados);  // max(num_operacion) + 1

#endif
