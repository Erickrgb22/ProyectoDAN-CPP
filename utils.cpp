#define _CRT_SECURE_NO_WARNINGS
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Limpia la pantalla (cls en Windows, clear en Unix)
void limpiar_pantalla() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

// Descarta caracteres pendientes en stdin
void limpiar_buffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

// Pausa hasta Enter y limpia pantalla
void pausar_y_limpiar() {
  printf("\nPresione Enter para continuar...");
  getchar();
  limpiar_pantalla();
}

// Lee un entero positivo validado. Reintenta hasta obtener uno válido.
int leerEntero() {
  long valor;
  char buffer[100];
  char *resto;

  while (1) {
    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
      return 0;
    if (buffer[0] == '\n') {
      printf("[!] Dejo vacio el campo, debe ingresar un valor por favor: ");
      continue;
    }
    valor = strtol(buffer, &resto, 10);
    if (resto == buffer || (*resto != '\n' && *resto != '\0')) {
      printf("[!] Entrada invalida solo se permiten numeros: ");
      continue;
    }
    if (valor < 0) {
      printf("[!] El numero no puede ser negativo: ");
      continue;
    }
    return int(valor);
  }
}

// Lee una cadena no vacía. Reintenta si el usuario presiona Enter sin texto.
void leerCadena(char *destino, int tam) {
  while (1) {
    if (fgets(destino, tam, stdin) == NULL)
      return;
    if (destino[0] == '\n') {
      printf("[!] Epa, esta vacio. Ingresa algo por favor: ");
      continue;
    }
    destino[strcspn(destino, "\n")] = 0;
    break;
  }
}

// Valida fecha en formato DD/MM/AAAA (día 1-31, mes 1-12, año 1-9999, bisiesto).
int validarFecha(char *fecha) {
  if (strlen(fecha) != 10)
    return 0;
  if (fecha[2] != '/' || fecha[5] != '/')
    return 0;
  char dia[3] = {fecha[0], fecha[1], '\0'};
  char mes[3] = {fecha[3], fecha[4], '\0'};
  char anio[5] = {fecha[6], fecha[7], fecha[8], fecha[9], '\0'};
  int d = atoi(dia);
  int m = atoi(mes);
  int a = atoi(anio);
  if (a < 1 || a > 9999)
    return 0;
  if (m < 1 || m > 12)
    return 0;
  int diasMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (m == 2 && ((a % 4 == 0 && a % 100 != 0) || a % 400 == 0))
    diasMes[1] = 29;
  if (d < 1 || d > diasMes[m - 1])
    return 0;
  return 1;
}

// Compara dos fechas DD/MM/AAAA. Retorna -1, 0, o 1.
int compararFechas(char *f1, char *f2) {
  struct tm t1 = {0}, t2 = {0};
  sscanf(f1, "%d/%d/%d", &t1.tm_mday, &t1.tm_mon, &t1.tm_year);
  sscanf(f2, "%d/%d/%d", &t2.tm_mday, &t2.tm_mon, &t2.tm_year);
  t1.tm_mon -= 1;
  t2.tm_mon -= 1;
  t1.tm_year -= 1900;
  t2.tm_year -= 1900;
  time_t v1 = mktime(&t1);
  time_t v2 = mktime(&t2);
  if (v1 < v2)
    return -1;
  if (v1 > v2)
    return 1;
  return 0;
}

// Escribe la fecha actual del sistema en formato DD/MM/AAAA.
void fechaHoy(char *destino) {
  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  sprintf(destino, "%02d/%02d/%04d", t->tm_mday, t->tm_mon + 1,
          t->tm_year + 1900);
}
