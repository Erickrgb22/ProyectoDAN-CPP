#include "utils.h"
#define _CRT_SECURE_NO_WARNINGS
#include "asociados.h"

// Agrega un asociado al inicio de la lista enlazada.
void agregarAsociado(Sasociado **p, int cod, char *nom, char *dir, char *tel) {
  Sasociado *nuevo = new Sasociado;
  nuevo->codigo = cod;
  strcpy(nuevo->nombre, nom);
  strcpy(nuevo->direccion, dir);
  strcpy(nuevo->telefono, tel);
  nuevo->pventas = NULL;
  nuevo->pnext = *p;
  *p = nuevo;
}

// Busca por código (cod!=-1) o por nombre (nom!=NULL). Retorna NULL si no encuentra.
Sasociado *buscarAsociado(Sasociado *p, int cod, char *nom) {
  while (p) {
    if ((cod != -1 && p->codigo == cod) || (nom && strcmp(p->nombre, nom) == 0))
      return p;
    p = p->pnext;
  }
  return NULL;
}

// Elimina por código. Retorna 1 si eliminó, 0 si no encontró.
int eliminarAsociado(Sasociado **p, int cod) {
  Sasociado *act = *p, *ant = NULL;
  while (act && act->codigo != cod) {
    ant = act;
    act = act->pnext;
  }
  if (!act)
    return 0;
  if (!ant)
    *p = act->pnext;
  else
    ant->pnext = act->pnext;
  delete act;
  return 1;
}

// Guarda la lista completa en asociados.txt (sobreescribe).
void guardarAsociados(Sasociado *p) {
  FILE *f = fopen("asociados.txt", "w");
  if (!f)
    return;
  while (p) {
    fprintf(f, "%d\n%s\n%s\n%s\n", p->codigo, p->nombre, p->direccion,
            p->telefono);
    p = p->pnext;
  }
  fclose(f);
}

// Carga asociados.txt y construye la lista enlazada.
void cargarAsociados(Sasociado **p) {
  *p = NULL;
  FILE *f = fopen("asociados.txt", "r");
  if (!f)
    return;
  char nom[50], dir[100], tel[20];
  int cod;
  while (fscanf(f, "%d\n", &cod) == 1) {
    fgets(nom, 50, f);
    nom[strcspn(nom, "\n")] = 0;
    fgets(dir, 100, f);
    dir[strcspn(dir, "\n")] = 0;
    fgets(tel, 20, f);
    tel[strcspn(tel, "\n")] = 0;

    Sasociado *nuevo = new Sasociado;
    nuevo->codigo = cod;
    strcpy(nuevo->nombre, nom);
    strcpy(nuevo->direccion, dir);
    strcpy(nuevo->telefono, tel);
    nuevo->pventas = NULL;
    nuevo->pnext = NULL;

    if (*p == NULL) {
      *p = nuevo;
    } else {
      Sasociado *aux = *p;
      while (aux->pnext)
        aux = aux->pnext;
      aux->pnext = nuevo;
    }
  }
  fclose(f);
}

// Submenú interactivo de asociados (agregar, buscar, modificar, eliminar, listar).
void menuAsociados(Sasociado **lista) {
  int op = -1, cod;
  char nom[50], dir[100], tel[20];
  Sasociado *b;
  while (op != 0) {
    limpiar_pantalla();
    printf("--- SUBMENU ASOCIADOS ---\n1. Agregar\n2. Buscar Codigo\n3. Buscar "
           "Nombre\n4. Modificar\n5. Eliminar\n6. Mostrar Todo\n0. "
           "Volver\nOpcion: ");
    op = leerEntero();
    limpiar_pantalla();
    if (op == 1) {
      printf("Codigo: ");
      cod = leerEntero();
      if (buscarAsociado(*lista, cod, NULL))
        printf("[!] Codigo duplicado.\n");
      else {
        printf("Nombre: ");
        leerCadena(nom, 50);
        printf("Direccion: ");
        leerCadena(dir, 100);
        while (1) {
          printf("Telefono: ");
          leerCadena(tel, 20);
          if (strlen(tel) >= 11) {
            break;
          } else {
            printf("[!] Error el numero de telefono debe constar de al menos "
                   "11 digitos \n");
          }
        }
        agregarAsociado(lista, cod, nom, dir, tel);
        guardarAsociados(*lista);
        printf("[+] Registrado.\n");
      }
      pausar_y_limpiar();
    } else if (op == 2 || op == 3) {
      if (op == 2) {
        printf("Codigo: ");
        cod = leerEntero();
        b = buscarAsociado(*lista, cod, NULL);
      } else {
        printf("Nombre: ");
        leerCadena(nom, 50);
        b = buscarAsociado(*lista, -1, nom);
      }
      if (b)
        printf("\n[i] Cod: %d | Nom: %s | Dir: %s | Tel: %s\n", b->codigo,
               b->nombre, b->direccion, b->telefono);
      else
        printf("[!] No encontrado.\n");
      pausar_y_limpiar();
    } else if (op == 4) {
      printf("Codigo a modificar: ");
      cod = leerEntero();
      b = buscarAsociado(*lista, cod, NULL);
      if (b) {
        int mop = -1;
        while (mop != 0) {
          limpiar_pantalla();
          printf("--- ASOCIADO: %s (Cod: %d) ---\n", b->nombre, b->codigo);
          printf("1. Nombre\n2. Direccion\n3. Telefono\n"
                 "4. Modificar todo\n0. Cancelar\nOpcion: ");
          mop = leerEntero();
          limpiar_pantalla();
          if (mop == 1) {
            printf("Nuevo Nombre: ");
            leerCadena(b->nombre, 50);
            guardarAsociados(*lista);
            printf("[+] Modificado.\n");
            pausar_y_limpiar();
            break;
          } else if (mop == 2) {
            printf("Nueva Direccion: ");
            leerCadena(b->direccion, 100);
            guardarAsociados(*lista);
            printf("[+] Modificado.\n");
            pausar_y_limpiar();
            break;
          } else if (mop == 3) {
            printf("Nuevo Telefono: ");
            while (1) {
              leerCadena(b->telefono, 20);
              if (strlen(b->telefono) >= 11)
                break;
              printf("[!] Error el numero de telefono debe constar de al menos "
                     "11 digitos\n[!] Nuevo Telefono: ");
            }
            guardarAsociados(*lista);
            printf("[+] Modificado.\n");
            pausar_y_limpiar();
            break;
          } else if (mop == 4) {
            printf("Nuevo Nombre: ");
            leerCadena(b->nombre, 50);
            printf("Nueva Direccion: ");
            leerCadena(b->direccion, 100);
            printf("Nuevo Telefono: ");
            while (1) {
              leerCadena(b->telefono, 20);
              if (strlen(b->telefono) >= 11)
                break;
              printf("[!] Error el numero de telefono debe constar de al menos "
                     "11 digitos\n[!] Nuevo Telefono: ");
            }
            guardarAsociados(*lista);
            printf("[+] Modificado.\n");
            pausar_y_limpiar();
            break;
          } else if (mop != 0)
            printf("[!] Opcion invalida.\n");
        }
      } else
        printf("[!] No encontrado.\n");
      pausar_y_limpiar();
    } else if (op == 5) {
      printf("Codigo a eliminar: ");
      cod = leerEntero();
      if (eliminarAsociado(lista, cod)) {
        guardarAsociados(*lista);
        printf("[+] Eliminado.\n");
      } else
        printf("[!] No encontrado.\n");
      pausar_y_limpiar();
    } else if (op == 6) {
      Sasociado *act = *lista;
      if (!act)
        printf("[i] Vacio.\n");
      while (act) {
        printf("Cod: %d | %s | %s | %s\n", act->codigo, act->nombre,
               act->direccion, act->telefono);
        act = act->pnext;
      }
      pausar_y_limpiar();
    }
  }
}
