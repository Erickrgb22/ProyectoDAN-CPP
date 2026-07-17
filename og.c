#define _CRT_SECURE_NO_WARNINGS

/*
 * UNIVERSIDAD CATÓLICA ANDRÉS BELLO
 * FACULTAD DE INGENIERÍA
 * ALGORITMOS Y ESTRUCTURAS DE DATOS
 *
 * INTEGRANTES DEL EQUIPO:
 * - [ESPINOZA, DANIEL]
 * - [MEJIAS, ELIEZER]
 */

#include <iostream>
#include <string.h>

using namespace std;

typedef struct Sventa {
    int num_operacion, producto, cantidad;
    float precio_unitario;
    char fecha[12];
    struct Sventa* prventas;
} Sventa;

typedef struct Sproducto {
    int codigo;
    char nombre[50], marca[50], descripcion[100];
    struct Sproducto* psig;
} Sproducto;

typedef struct Sasociado {
    int codigo;
    char nombre[50], direccion[100], telefono[20];
    struct Sasociado* pnext;
    Sventa* pventas;
} Sasociado;

void limpiar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausar_y_limpiar() {
    printf("\nPresione Enter para continuar...");
    getchar();
    system("cls");
}

int leerEntero() {
    int valor;
    while (scanf("%d", &valor) != 1) {
        printf("[!] Entrada invalida. Ingrese un numero entero: ");
        limpiar_buffer();
    }
    limpiar_buffer();
    return valor;
}

void leerCadena(char* destino, int tam) {
    fgets(destino, tam, stdin);
    destino[strcspn(destino, "\n")] = 0;
}

void agregarProducto(Sproducto** p, int cod, char* nom, char* mar, char* desc) {
    Sproducto* nuevo = new Sproducto;
    nuevo->codigo = cod;
    strcpy(nuevo->nombre, nom); strcpy(nuevo->marca, mar); strcpy(nuevo->descripcion, desc);
    nuevo->psig = *p; *p = nuevo;
}

Sproducto* buscarProducto(Sproducto* p, int cod, char* nom) {
    while (p) {
        if ((cod != -1 && p->codigo == cod) || (nom && strcmp(p->nombre, nom) == 0)) return p;
        p = p->psig;
    }
    return NULL;
}

int eliminarProducto(Sproducto** p, int cod) {
    Sproducto* act = *p, * ant = NULL;
    while (act && act->codigo != cod) { ant = act; act = act->psig; }
    if (!act) return 0;
    if (!ant) *p = act->psig; else ant->psig = act->psig;
    delete act;
    return 1;
}

void guardarProductos(Sproducto* p) {
    FILE* f = fopen("productos.txt", "w");
    if (!f) return;
    while (p) {
        fprintf(f, "%d\n%s\n%s\n%s\n", p->codigo, p->nombre, p->marca, p->descripcion);
        p = p->psig;
    }
    fclose(f);
}

void cargarProductos(Sproducto** p) {
    *p = NULL;
    FILE* f = fopen("productos.txt", "r");
    if (!f) return;
    char nom[50], mar[50], desc[100]; int cod;
    while (fscanf(f, "%d\n", &cod) == 1) {
        fgets(nom, 50, f); nom[strcspn(nom, "\n")] = 0;
        fgets(mar, 50, f); mar[strcspn(mar, "\n")] = 0;
        fgets(desc, 100, f); desc[strcspn(desc, "\n")] = 0;

        Sproducto* nuevo = new Sproducto;
        nuevo->codigo = cod;
        strcpy(nuevo->nombre, nom); strcpy(nuevo->marca, mar); strcpy(nuevo->descripcion, desc);
        nuevo->psig = NULL;

        if (*p == NULL) {
            *p = nuevo;
        }
        else {
            Sproducto* aux = *p;
            while (aux->psig) aux = aux->psig;
            aux->psig = nuevo;
        }
    }
    fclose(f);
}

void agregarAsociado(Sasociado** p, int cod, char* nom, char* dir, char* tel) {
    Sasociado* nuevo = new Sasociado;
    nuevo->codigo = cod;
    strcpy(nuevo->nombre, nom); strcpy(nuevo->direccion, dir); strcpy(nuevo->telefono, tel);
    nuevo->pventas = NULL; nuevo->pnext = *p; *p = nuevo;
}

Sasociado* buscarAsociado(Sasociado* p, int cod, char* nom) {
    while (p) {
        if ((cod != -1 && p->codigo == cod) || (nom && strcmp(p->nombre, nom) == 0)) return p;
        p = p->pnext;
    }
    return NULL;
}

int eliminarAsociado(Sasociado** p, int cod) {
    Sasociado* act = *p, * ant = NULL;
    while (act && act->codigo != cod) { ant = act; act = act->pnext; }
    if (!act) return 0;
    if (!ant) *p = act->pnext; else ant->pnext = act->pnext;
    delete act;
    return 1;
}

void guardarAsociados(Sasociado* p) {
    FILE* f = fopen("asociados.txt", "w");
    if (!f) return;
    while (p) {
        fprintf(f, "%d\n%s\n%s\n%s\n", p->codigo, p->nombre, p->direccion, p->telefono);
        p = p->pnext;
    }
    fclose(f);
}

void cargarAsociados(Sasociado** p) {
    *p = NULL;
    FILE* f = fopen("asociados.txt", "r");
    if (!f) return;
    char nom[50], dir[100], tel[20]; int cod;
    while (fscanf(f, "%d\n", &cod) == 1) {
        fgets(nom, 50, f); nom[strcspn(nom, "\n")] = 0;
        fgets(dir, 100, f); dir[strcspn(dir, "\n")] = 0;
        fgets(tel, 20, f); tel[strcspn(tel, "\n")] = 0;

        Sasociado* nuevo = new Sasociado;
        nuevo->codigo = cod;
        strcpy(nuevo->nombre, nom); strcpy(nuevo->direccion, dir); strcpy(nuevo->telefono, tel);
        nuevo->pventas = NULL; nuevo->pnext = NULL;

        if (*p == NULL) {
            *p = nuevo;
        }
        else {
            Sasociado* aux = *p;
            while (aux->pnext) aux = aux->pnext;
            aux->pnext = nuevo;
        }
    }
    fclose(f);
}

void menuProductos(Sproducto** lista) {
    int op = -1, cod; char nom[50], mar[50], desc[100];
    Sproducto* b;
    while (op != 0) {
        system("cls");
        printf("--- SUBMENU PRODUCTOS ---\n1. Agregar\n2. Buscar Codigo\n3. Buscar Nombre\n4. Modificar\n5. Eliminar\n6. Mostrar Todo\n0. Volver\nOpcion: ");
        op = leerEntero();
        system("cls");
        if (op == 1) {
            printf("Codigo: "); cod = leerEntero();
            if (buscarProducto(*lista, cod, NULL)) printf("[!] Codigo duplicado.\n");
            else {
                printf("Nombre: "); leerCadena(nom, 50);
                printf("Marca: "); leerCadena(mar, 50);
                printf("Desc: "); leerCadena(desc, 100);
                agregarProducto(lista, cod, nom, mar, desc); guardarProductos(*lista);
                printf("[+] Registrado.\n");
            }
            pausar_y_limpiar();
        }
        else if (op == 2 || op == 3) {
            if (op == 2) { printf("Codigo: "); cod = leerEntero(); b = buscarProducto(*lista, cod, NULL); }
            else { printf("Nombre: "); leerCadena(nom, 50); b = buscarProducto(*lista, -1, nom); }
            if (b) printf("\n[i] Cod: %d | Nom: %s | Mar: %s | Desc: %s\n", b->codigo, b->nombre, b->marca, b->descripcion);
            else printf("[!] No encontrado.\n");
            pausar_y_limpiar();
        }
        else if (op == 4) {
            printf("Codigo a modificar: "); cod = leerEntero();
            b = buscarProducto(*lista, cod, NULL);
            if (b) {
                printf("Nuevo Nombre: "); leerCadena(b->nombre, 50);
                printf("Nueva Marca: "); leerCadena(b->marca, 50);
                printf("Nueva Desc: "); leerCadena(b->descripcion, 100);
                guardarProductos(*lista); printf("[+] Modificado.\n");
            }
            else printf("[!] No encontrado.\n");
            pausar_y_limpiar();
        }
        else if (op == 5) {
            printf("Codigo a eliminar: "); cod = leerEntero();
            if (eliminarProducto(lista, cod)) { guardarProductos(*lista); printf("[+] Eliminado.\n"); }
            else printf("[!] No encontrado.\n");
            pausar_y_limpiar();
        }
        else if (op == 6) {
            Sproducto* act = *lista;
            if (!act) printf("[i] Vacio.\n");
            while (act) { printf("Cod: %d | %s | %s | %s\n", act->codigo, act->nombre, act->marca, act->descripcion); act = act->psig; }
            pausar_y_limpiar();
        }
    }
}

void menuAsociados(Sasociado** lista) {
    int op = -1, cod; char nom[50], dir[100], tel[20];
    Sasociado* b;
    while (op != 0) {
        system("cls");
        printf("--- SUBMENU ASOCIADOS ---\n1. Agregar\n2. Buscar Codigo\n3. Buscar Nombre\n4. Modificar\n5. Eliminar\n6. Mostrar Todo\n0. Volver\nOpcion: ");
        op = leerEntero();
        system("cls");
        if (op == 1) {
            printf("Codigo: "); cod = leerEntero();
            if (buscarAsociado(*lista, cod, NULL)) printf("[!] Codigo duplicado.\n");
            else {
                printf("Nombre: "); leerCadena(nom, 50);
                printf("Direccion: "); leerCadena(dir, 100);
                printf("Telefono: "); leerCadena(tel, 20);
                agregarAsociado(lista, cod, nom, dir, tel); guardarAsociados(*lista);
                printf("[+] Registrado.\n");
            }
            pausar_y_limpiar();
        }
        else if (op == 2 || op == 3) {
            if (op == 2) { printf("Codigo: "); cod = leerEntero(); b = buscarAsociado(*lista, cod, NULL); }
            else { printf("Nombre: "); leerCadena(nom, 50); b = buscarAsociado(*lista, -1, nom); }
            if (b) printf("\n[i] Cod: %d | Nom: %s | Dir: %s | Tel: %s\n", b->codigo, b->nombre, b->direccion, b->telefono);
            else printf("[!] No encontrado.\n");
            pausar_y_limpiar();
        }
        else if (op == 4) {
            printf("Codigo a modificar: "); cod = leerEntero();
            b = buscarAsociado(*lista, cod, NULL);
            if (b) {
                printf("Nuevo Nombre: "); leerCadena(b->nombre, 50);
                printf("Nueva Direccion: "); leerCadena(b->direccion, 100);
                printf("Nuevo Telefono: "); leerCadena(b->telefono, 20);
                guardarAsociados(*lista); printf("[+] Modificado.\n");
            }
            else printf("[!] No encontrado.\n");
            pausar_y_limpiar();
        }
        else if (op == 5) {
            printf("Codigo a eliminar: "); cod = leerEntero();
            if (eliminarAsociado(lista, cod)) { guardarAsociados(*lista); printf("[+] Eliminado.\n"); }
            else printf("[!] No encontrado.\n");
            pausar_y_limpiar();
        }
        else if (op == 6) {
            Sasociado* act = *lista;
            if (!act) printf("[i] Vacio.\n");
            while (act) { printf("Cod: %d | %s | %s | %s\n", act->codigo, act->nombre, act->direccion, act->telefono); act = act->pnext; }
            pausar_y_limpiar();
        }
    }
}

int main() {
    Sproducto* listaProductos = NULL;
    Sasociado* listaAsociados = NULL;
    cargarProductos(&listaProductos);
    cargarAsociados(&listaAsociados);

    int op = -1;
    while (op != 0) {
        system("cls");
        printf("=== CONTROL DIRVEN ===\n1. Asociados\n2. Productos\n3. Ventas (Etapa 2)\n0. Salir\nOpcion: ");
        op = leerEntero();
        system("cls");

        if (op == 1) menuAsociados(&listaAsociados);
        else if (op == 2) menuProductos(&listaProductos);
        else if (op == 3) {
            printf("[!] Ventas no disponible en Etapa 1.\n");
            pausar_y_limpiar();
        }
    }

    return 0;
}