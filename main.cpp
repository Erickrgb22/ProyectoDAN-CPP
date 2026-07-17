#define _CRT_SECURE_NO_WARNINGS

/*
 * UNIVERSIDAD CATOLICA ANDRES BELLO
 * FACULTAD DE INGENIERIA
 * ALGORITMOS Y ESTRUCTURAS DE DATOS
 *
 * INTEGRANTES DEL EQUIPO:
 * - [ESPINOZA, DANIEL]
 * - [MEJIAS, ELIEZER]
 *
 * PROYECTO: Sistema de Control DIRVEN
 * Descripcion: Sistema de gestion de asociados, productos y ventas
 * para el control de inventarios y operaciones comerciales.
 */

#include "asociados.h"
#include "productos.h"
#include "reportes.h"
#include "utils.h"
#include "ventas.h"
#include <iostream>

using namespace std;

// Punto de entrada: carga datos desde archivos y ejecuta el menú principal.
int main() {
  Sproducto *listaProductos = NULL;
  Sasociado *listaAsociados = NULL;
  cargarProductos(&listaProductos);
  cargarAsociados(&listaAsociados);
  cargarVentas(&listaAsociados);

  int op = -1;
  while (op != 0) {
    limpiar_pantalla();
    printf("=== CONTROL DIRVEN ===\n1. Asociados\n2. Productos\n3. Ventas\n"
           "0. Salir\nOpcion: ");
    op = leerEntero();
    limpiar_pantalla();

    if (op == 1)
      menuAsociados(&listaAsociados);
    else if (op == 2)
      menuProductos(&listaProductos);
    else if (op == 3)
      menuVentas(&listaAsociados, listaProductos);
  }

  return 0;
}
