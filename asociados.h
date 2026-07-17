#ifndef ASOCIADOS_H
#define ASOCIADOS_H

#include "utils.h"

// Módulo de asociados (vendedores): CRUD sobre lista enlazada con persistencia en asociados.txt

void agregarAsociado(Sasociado **p, int cod, char *nom, char *dir, char *tel);
Sasociado *buscarAsociado(Sasociado *p, int cod, char *nom);  // cod=-1 para buscar por nombre
int eliminarAsociado(Sasociado **p, int cod);
void guardarAsociados(Sasociado *p);     // escribe lista a asociados.txt
void cargarAsociados(Sasociado **p);    // lee asociados.txt a lista
void menuAsociados(Sasociado **lista);  // submenú interactivo

#endif
