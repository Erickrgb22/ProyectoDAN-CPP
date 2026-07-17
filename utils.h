#ifndef UTILS_H
#define UTILS_H

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

typedef struct Sventa {
  int num_operacion;
  int producto;
  int cantidad;
  float precio_unitario;
  char fecha[12];
  struct Sventa *prventas;
} Sventa;

typedef struct Sproducto {
  int codigo;
  char nombre[50];
  char marca[50];
  char descripcion[100];
  struct Sproducto *psig;
} Sproducto;

typedef struct Sasociado {
  int codigo;
  char nombre[50];
  char direccion[100];
  char telefono[20];
  struct Sasociado *pnext;
  Sventa *pventas;
} Sasociado;

void limpiar_pantalla();
void limpiar_buffer();
void pausar_y_limpiar();
int leerEntero();
void leerCadena(char *destino, int tam);

#endif
