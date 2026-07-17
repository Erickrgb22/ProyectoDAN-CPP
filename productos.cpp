#define _CRT_SECURE_NO_WARNINGS
#include "productos.h"

void agregarProducto(Sproducto **p, int cod, char *nom, char *mar, char *desc) {
  Sproducto *nuevo = new Sproducto;
  nuevo->codigo = cod;
  strcpy(nuevo->nombre, nom);
  strcpy(nuevo->marca, mar);
  strcpy(nuevo->descripcion, desc);
  nuevo->psig = *p;
  *p = nuevo;
}

Sproducto *buscarProducto(Sproducto *p, int cod, char *nom) {
  while (p) {
    if ((cod != -1 && p->codigo == cod) || (nom && strcmp(p->nombre, nom) == 0))
      return p;
    p = p->psig;
  }
  return NULL;
}

int eliminarProducto(Sproducto **p, int cod) {
  Sproducto *act = *p, *ant = NULL;
  while (act && act->codigo != cod) {
    ant = act;
    act = act->psig;
  }
  if (!act)
    return 0;
  if (!ant)
    *p = act->psig;
  else
    ant->psig = act->psig;
  delete act;
  return 1;
}

void guardarProductos(Sproducto *p) {
  FILE *f = fopen("productos.txt", "w");
  if (!f)
    return;
  while (p) {
    fprintf(f, "%d\n%s\n%s\n%s\n", p->codigo, p->nombre, p->marca,
            p->descripcion);
    p = p->psig;
  }
  fclose(f);
}

void cargarProductos(Sproducto **p) {
  *p = NULL;
  FILE *f = fopen("productos.txt", "r");
  if (!f)
    return;
  char nom[50], mar[50], desc[100];
  int cod;
  while (fscanf(f, "%d\n", &cod) == 1) {
    fgets(nom, 50, f);
    nom[strcspn(nom, "\n")] = 0;
    fgets(mar, 50, f);
    mar[strcspn(mar, "\n")] = 0;
    fgets(desc, 100, f);
    desc[strcspn(desc, "\n")] = 0;

    Sproducto *nuevo = new Sproducto;
    nuevo->codigo = cod;
    strcpy(nuevo->nombre, nom);
    strcpy(nuevo->marca, mar);
    strcpy(nuevo->descripcion, desc);
    nuevo->psig = NULL;

    if (*p == NULL) {
      *p = nuevo;
    } else {
      Sproducto *aux = *p;
      while (aux->psig)
        aux = aux->psig;
      aux->psig = nuevo;
    }
  }
  fclose(f);
}

void menuProductos(Sproducto **lista) {
  int op = -1, cod;
  char nom[50], mar[50], desc[100];
  Sproducto *b;
  while (op != 0) {
    limpiar_pantalla();
    printf("--- SUBMENU PRODUCTOS ---\n1. Agregar\n2. Buscar Codigo\n3. Buscar "
           "Nombre\n4. Modificar\n5. Eliminar\n6. Mostrar Todo\n0. "
           "Volver\nOpcion: ");
    op = leerEntero();
    limpiar_pantalla();
    if (op == 1) {
      printf("Codigo: ");
      cod = leerEntero();
      if (buscarProducto(*lista, cod, NULL))
        printf("[!] Codigo duplicado.\n");
      else {
        printf("Nombre: ");
        leerCadena(nom, 50);
        printf("Marca: ");
        leerCadena(mar, 50);
        printf("Desc: ");
        leerCadena(desc, 100);
        agregarProducto(lista, cod, nom, mar, desc);
        guardarProductos(*lista);
        printf("[+] Registrado.\n");
      }
      pausar_y_limpiar();
    } else if (op == 2 || op == 3) {
      if (op == 2) {
        printf("Codigo: ");
        cod = leerEntero();
        b = buscarProducto(*lista, cod, NULL);
      } else {
        printf("Nombre: ");
        leerCadena(nom, 50);
        b = buscarProducto(*lista, -1, nom);
      }
      if (b)
        printf("\n[i] Cod: %d | Nom: %s | Mar: %s | Desc: %s\n", b->codigo,
               b->nombre, b->marca, b->descripcion);
      else
        printf("[!] No encontrado.\n");
      pausar_y_limpiar();
    } else if (op == 4) {
      printf("Codigo a modificar: ");
      cod = leerEntero();
      b = buscarProducto(*lista, cod, NULL);
      if (b) {
        printf("Nuevo Nombre: ");
        leerCadena(b->nombre, 50);
        printf("Nueva Marca: ");
        leerCadena(b->marca, 50);
        printf("Nueva Desc: ");
        leerCadena(b->descripcion, 100);
        guardarProductos(*lista);
        printf("[+] Modificado.\n");
      } else
        printf("[!] No encontrado.\n");
      pausar_y_limpiar();
    } else if (op == 5) {
      printf("Codigo a eliminar: ");
      cod = leerEntero();
      if (eliminarProducto(lista, cod)) {
        guardarProductos(*lista);
        printf("[+] Eliminado.\n");
      } else
        printf("[!] No encontrado.\n");
      pausar_y_limpiar();
    } else if (op == 6) {
      Sproducto *act = *lista;
      if (!act)
        printf("[i] Vacio.\n");
      while (act) {
        printf("Cod: %d | %s | %s | %s\n", act->codigo, act->nombre, act->marca,
               act->descripcion);
        act = act->psig;
      }
      pausar_y_limpiar();
    }
  }
}
