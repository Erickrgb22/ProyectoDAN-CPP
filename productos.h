#ifndef PRODUCTOS_H
#define PRODUCTOS_H

#include "utils.h"

void agregarProducto(Sproducto **p, int cod, char *nom, char *mar, char *desc, float precio);
Sproducto *buscarProducto(Sproducto *p, int cod, char *nom);
int eliminarProducto(Sproducto **p, int cod);
void guardarProductos(Sproducto *p);
void cargarProductos(Sproducto **p);
void menuProductos(Sproducto **lista);

#endif
