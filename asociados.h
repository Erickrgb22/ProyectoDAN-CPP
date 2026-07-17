#ifndef ASOCIADOS_H
#define ASOCIADOS_H

#include "utils.h"

void agregarAsociado(Sasociado **p, int cod, char *nom, char *dir, char *tel);
Sasociado *buscarAsociado(Sasociado *p, int cod, char *nom);
int eliminarAsociado(Sasociado **p, int cod);
void guardarAsociados(Sasociado *p);
void cargarAsociados(Sasociado **p);
void menuAsociados(Sasociado **lista);

#endif
