#ifndef PRODUCTOS_H
#define PRODUCTOS_H

#include "utils.h"

// Módulo de productos: CRUD sobre lista enlazada con persistencia en productos.txt

void agregarProducto(Sproducto **p, int cod, char *nom, char *mar, char *desc, float precio);
Sproducto *buscarProducto(Sproducto *p, int cod, char *nom);  // cod=-1 para buscar por nombre
int eliminarProducto(Sproducto **p, int cod);
void guardarProductos(Sproducto *p);     // escribe lista a productos.txt
void cargarProductos(Sproducto **p);    // lee productos.txt a lista
void menuProductos(Sproducto **lista);  // submenú interactivo

#endif
