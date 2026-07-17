#ifndef UTILS_H
#define UTILS_H

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

using namespace std;

/* ---- Structs ---- */

// Venta realizada por un asociado. Se guarda en lista enlazada (prventas).
typedef struct Sventa {
  int num_operacion; // ID único de la operación
  int asociado;      // código del asociado (vendedor)
  int producto;      // código del producto vendido
  int cantidad;
  float precio_unitario;
  char fecha[12];    // formato DD/MM/AAAA
  struct Sventa *prventas;
} Sventa;

// Producto del inventario. Lista enlazada por psig.
typedef struct Sproducto {
  int codigo;
  char nombre[50];
  char marca[50];
  char descripcion[100];
  float precio;
  struct Sproducto *psig;
} Sproducto;

// Asociado (vendedor). Lista enlazada por pnext, con lista de ventas propia.
typedef struct Sasociado {
  int codigo;
  char nombre[50];
  char direccion[100];
  char telefono[20];
  struct Sasociado *pnext;
  Sventa *pventas; // lista de ventas de este asociado
} Sasociado;

/* ---- Utilidades de entrada/salida ---- */

void limpiar_pantalla();                  // cls (Windows) o clear (Unix)
void limpiar_buffer();                    // descarta stdin
void pausar_y_limpiar();                  // "Presione Enter" + limpiar
int leerEntero();                         // entero positivo validado
void leerCadena(char *destino, int tam);  // cadena no vacía

/* ---- Fechas (formato DD/MM/AAAA) ---- */

int validarFecha(char *fecha);            // 1= válida, 0= inválida
int compararFechas(char *f1, char *f2);   // -1, 0, 1
void fechaHoy(char *destino);             // escribe la fecha actual

#endif
