#ifndef VENTAS_H
#define VENTAS_H

#include "utils.h"

void agregarVenta(Sasociado *listaAsociados, Sasociado *vendedor, Sproducto *listaProductos);
void consultarVenta(Sasociado *vendedor, Sproducto *listaProductos);
void eliminarVenta(Sasociado *vendedor);
void mostrarVentasRango(Sasociado *vendedor, Sproducto *listaProductos);
void guardarVentas(Sasociado *listaAsociados);
void cargarVentas(Sasociado **listaAsociados);
void menuVentas(Sasociado **listaAsociados, Sproducto *listaProductos);
int siguienteNumOperacion(Sasociado *listaAsociados);

#endif
