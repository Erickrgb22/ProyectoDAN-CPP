#define _CRT_SECURE_NO_WARNINGS
#include "utils.h"
#include <stdio.h>
#include <stdlib.h> // Necesaria para strtol si nesto no puedo hacer la validacion en leerEntero()
#include <string.h> // Necesaria para strcspn sin esto no puedo validar en leerCadena()
// funcion con directiva de compilacion, si es windows usa comando cls si basado
// en UNIX usa clear
void limpiar_pantalla() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

void limpiar_buffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

void pausar_y_limpiar() {
  printf("\nPresione Enter para continuar...");
  getchar();
  limpiar_pantalla();
}

// @EliezerDaniel
/* Esta funcion es para leer un numero entero, exclusivamente un numero entero y
 * POSITIVO Solamente NUMEROS ENTEROS, Y obliga a su correcta insercion, no
 * permite buffer vacio o nuevas lineas vacias
 */

int leerEntero() {
  long valor; // strol devuelve un long despues lo castearemos a un interger
  char buffer[100]; // se coloca un limite de 100 para evitar problemas de
                    // overflow
  char *resto; // es el puntero que usa strtol para validar si el cursor quedo
               // sobre una letra

  while (1) { // inicio del bucle
    if (fgets(buffer, sizeof(buffer), stdin) ==
        NULL) // obtiene el texto del terminal
      return 0;
    if (buffer[0] == '\n') { // si el buffer solo tiene un caracter de nueva
                             // linea imprime un mensaje de warning
      printf("[!] Dejo vacio el campo, debe ingresar un valor por favor: ");
      continue;
    }
    valor = strtol(
        buffer, &resto,
        10); // parsea el buffer en busca exclusivamente de numeros enteros
    if (resto == buffer ||
        (*resto != '\n' &&
         *resto != '\0')) { // si hay otros caracteres diferentes de numeros
                            // muestra un warning
      printf("[!] Entrada invalida solo se permiten numeros: ");
      continue;
    }
    if (valor <
        0) { // si el numero entero ingresado es negativo imprime un warning
      printf("[!] El numero no puede ser negativo: ");
      continue;
    }
    return int(valor); // si pasa todas la validaciones devuelve el entero, aca
                       // es donde dije que se iba a castear como un int
    printf("[!] Entrada invalida. Ingrese un numero entero: ");
  }
}

// funcion vieja bug, lee el return y no devuelve mensaje de warning
/*
int leerEntero() {
  int valor;
  while (scanf("%d", &valor) != 1) {
    printf("[!] Entrada invalida. Ingrese un numero entero: ");
    limpiar_buffer();
  }
  limpiar_buffer();
  return valor;
}
*/

void leerCadena(char *destino, int tam) {
  while (1) {
    if (fgets(destino, tam, stdin) == NULL) {
      return;
    }

    // Evaluamos si el primer carácter es el Enter si no es pues imprime un
    // warning
    if (destino[0] == '\n') {
      printf("[!] Epa, esta vacio. Ingresa algo por favor: ");
      continue; // Volvemos a pedir la entrada
    }

    // Si pasamos la validación, quitamos el '\n' y lo cambiamos por '\0'
    destino[strcspn(destino, "\n")] = 0;

    // Salimos del ciclo porque ya leímos una cadena válida
    break;
  }
}

// Funcion vieja tiene un bug que hace que ingrese un /n en el archivo de texto
// plano
/*
void leerCadena(char *destino, int tam) {
  fgets(destino, tam, stdin);
  destino[strcspn(destino, "\n")] = 0;
}
*/
