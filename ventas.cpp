#define _CRT_SECURE_NO_WARNINGS
#include "ventas.h"
#include "asociados.h"
#include "productos.h"

// Retorna el próximo número de operación (máximo actual + 1).
int siguienteNumOperacion(Sasociado *listaAsociados) {
  int max = 0;
  while (listaAsociados) {
    Sventa *v = listaAsociados->pventas;
    while (v) {
      if (v->num_operacion > max)
        max = v->num_operacion;
      v = v->prventas;
    }
    listaAsociados = listaAsociados->pnext;
  }
  return max + 1;
}

// Guarda todas las ventas de todos los asociados en ventas.txt (sobreescribe).
void guardarVentas(Sasociado *listaAsociados) {
  FILE *f = fopen("ventas.txt", "w");
  if (!f)
    return;
  while (listaAsociados) {
    Sventa *v = listaAsociados->pventas;
    while (v) {
      fprintf(f, "%d\n%d\n%d\n%d\n%.2f\n%s\n", v->num_operacion, v->asociado,
              v->producto, v->cantidad, v->precio_unitario, v->fecha);
      v = v->prventas;
    }
    listaAsociados = listaAsociados->pnext;
  }
  fclose(f);
}

// Lee ventas.txt y vincula cada venta al asociado correspondiente (pventas).
void cargarVentas(Sasociado **listaAsociados) {
  FILE *f = fopen("ventas.txt", "r");
  if (!f)
    return;
  int numOp, codAsociado, codProducto, cantidad;
  float precioUnitario;
  char fecha[12];
  while (fscanf(f, "%d\n", &numOp) == 1) {
    fscanf(f, "%d\n", &codAsociado);
    fscanf(f, "%d\n", &codProducto);
    fscanf(f, "%d\n", &cantidad);
    fscanf(f, "%f\n", &precioUnitario);
    fgets(fecha, 12, f);
    fecha[strcspn(fecha, "\n")] = 0;

    Sasociado *asoc = buscarAsociado(*listaAsociados, codAsociado, NULL);
    if (asoc) {
      Sventa *nueva = new Sventa;
      nueva->num_operacion = numOp;
      nueva->asociado = codAsociado;
      nueva->producto = codProducto;
      nueva->cantidad = cantidad;
      nueva->precio_unitario = precioUnitario;
      strcpy(nueva->fecha, fecha);
      nueva->prventas = asoc->pventas;
      asoc->pventas = nueva;
    }
  }
  fclose(f);
}

// Agrega una venta: busca producto, toma precio del registro, valida fecha (Enter = hoy).
void agregarVenta(Sasociado *listaAsociados, Sasociado *vendedor, Sproducto *listaProductos) {
  int codProd;
  char nomProd[50];
  int cantidad;
  char fecha[12];
  Sproducto *prod = NULL;

  while (1) {
    printf("Buscar producto por (1) Codigo o (2) Nombre: ");
    int op = leerEntero();
    limpiar_pantalla();
    if (op == 1) {
      printf("Codigo del producto: ");
      codProd = leerEntero();
      prod = buscarProducto(listaProductos, codProd, NULL);
    } else if (op == 2) {
      printf("Nombre del producto: ");
      leerCadena(nomProd, 50);
      prod = buscarProducto(listaProductos, -1, nomProd);
    } else {
      printf("[!] Opcion invalida.\n");
      continue;
    }
    break;
  }

  if (!prod) {
    printf("[!] Producto no encontrado.\n");
    pausar_y_limpiar();
    return;
  }

  limpiar_pantalla();
  printf("Producto: %s | Marca: %s | Precio: %.2f\n", prod->nombre,
         prod->marca, prod->precio);

  printf("Cantidad: ");
  cantidad = leerEntero();

  printf("Fecha (DD/MM/AAAA, Enter = hoy): ");
  fgets(fecha, 12, stdin);
  fecha[strcspn(fecha, "\n")] = 0;
  if (strlen(fecha) == 0)
    fechaHoy(fecha);
  while (!validarFecha(fecha)) {
    printf("[!] Fecha invalida. Use formato DD/MM/AAAA: ");
    leerCadena(fecha, 12);
  }

  int numOp = siguienteNumOperacion(vendedor);

  Sventa *nueva = new Sventa;
  nueva->num_operacion = numOp;
  nueva->asociado = vendedor->codigo;
  nueva->producto = prod->codigo;
  nueva->cantidad = cantidad;
  nueva->precio_unitario = prod->precio;
  strcpy(nueva->fecha, fecha);
  nueva->prventas = vendedor->pventas;
  vendedor->pventas = nueva;
  guardarVentas(listaAsociados);

  limpiar_pantalla();
  printf("[+] Venta registrada. Num Operacion: %d\n", numOp);
  printf("    Vendedor: %s\n", vendedor->nombre);
  printf("    Producto: %s | Cant: %d | Precio Unit: %.2f | Total: %.2f\n",
         prod->nombre, cantidad, prod->precio, cantidad * prod->precio);
  printf("    Fecha: %s\n", fecha);
  pausar_y_limpiar();
}

// Consulta una venta por número de operación y muestra todos los datos.
void consultarVenta(Sasociado *vendedor, Sproducto *listaProductos) {
  printf("Numero de operacion: ");
  int numOp = leerEntero();
  limpiar_pantalla();

  Sventa *v = vendedor->pventas;
  while (v) {
    if (v->num_operacion == numOp) {
      Sproducto *prod = buscarProducto(listaProductos, v->producto, NULL);
      printf("--- OPERACION #%d ---\n", v->num_operacion);
      printf("Vendedor: %s (Cod: %d)\n", vendedor->nombre, vendedor->codigo);
      if (prod) {
        printf("Producto: %s | Marca: %s\n", prod->nombre, prod->marca);
        printf("Descripcion: %s\n", prod->descripcion);
      } else {
        printf("Producto Cod: %d (no encontrado en lista)\n", v->producto);
      }
      printf("Cantidad: %d\n", v->cantidad);
      printf("Precio Unitario: %.2f\n", v->precio_unitario);
      printf("Monto Total: %.2f\n", v->cantidad * v->precio_unitario);
      printf("Fecha: %s\n", v->fecha);
      pausar_y_limpiar();
      return;
    }
    v = v->prventas;
  }
  printf("[!] Operacion no encontrada para este vendedor.\n");
  pausar_y_limpiar();
}

// Elimina una venta por número de operación y guarda a archivo.
void eliminarVenta(Sasociado *vendedor) {
  printf("Numero de operacion a eliminar: ");
  int numOp = leerEntero();
  limpiar_pantalla();

  Sventa *act = vendedor->pventas, *ant = NULL;
  while (act && act->num_operacion != numOp) {
    ant = act;
    act = act->prventas;
  }
  if (!act) {
    printf("[!] Operacion no encontrada.\n");
    pausar_y_limpiar();
    return;
  }
  if (!ant)
    vendedor->pventas = act->prventas;
  else
    ant->prventas = act->prventas;
  delete act;
  guardarVentas(vendedor);
  printf("[+] Venta eliminada.\n");
  pausar_y_limpiar();
}

// Muestra ventas del vendedor en un rango de fechas (DD/MM/AAAA), ordenadas por operación.
void mostrarVentasRango(Sasociado *vendedor, Sproducto *listaProductos) {
  char fechaInicio[12], fechaFin[12];
  do {
    printf("Fecha inicio (DD/MM/AAAA): ");
    leerCadena(fechaInicio, 12);
    if (!validarFecha(fechaInicio))
      printf("[!] Fecha invalida. Use formato DD/MM/AAAA.\n");
  } while (!validarFecha(fechaInicio));
  do {
    printf("Fecha fin (DD/MM/AAAA): ");
    leerCadena(fechaFin, 12);
    if (!validarFecha(fechaFin))
      printf("[!] Fecha invalida. Use formato DD/MM/AAAA.\n");
  } while (!validarFecha(fechaFin));
  limpiar_pantalla();

  printf("--- VENTAS DE %s ENTRE %s Y %s ---\n", vendedor->nombre,
         fechaInicio, fechaFin);
  printf("%-6s  %-12s  %-10s  %-8s  %-10s  %-10s\n", "Op", "Producto",
         "Cantidad", "P.Unit", "Total", "Fecha");

  Sventa *v = vendedor->pventas;
  int encontrado = 0;
  while (v) {
    if (compararFechas(v->fecha, fechaInicio) >= 0 &&
        compararFechas(v->fecha, fechaFin) <= 0) {
      Sproducto *prod = buscarProducto(listaProductos, v->producto, NULL);
      char nomProd[50] = "---";
      if (prod)
        strcpy(nomProd, prod->nombre);
      printf("%-6d  %-12s  %-10d  %-8.2f  %-10.2f  %s\n", v->num_operacion,
             nomProd, v->cantidad, v->precio_unitario,
             v->cantidad * v->precio_unitario, v->fecha);
      encontrado = 1;
    }
    v = v->prventas;
  }
  if (!encontrado)
    printf("[i] No hay ventas en ese rango de fechas.\n");
  pausar_y_limpiar();
}

// Submenú de ventas: selección de vendedor + CRUD de ventas.
void menuVentas(Sasociado **listaAsociados, Sproducto *listaProductos) {
  int op = -1;
  while (op != 0) {
    limpiar_pantalla();
    printf("--- SUBMENU VENTAS ---\n");
    printf("Seleccione un vendedor (asociado) para continuar.\n\n");
    printf("Buscar vendedor por (1) Codigo o (2) Nombre: ");
    op = leerEntero();
    limpiar_pantalla();

    Sasociado *vendedor = NULL;
    if (op == 1) {
      printf("Codigo del vendedor: ");
      int cod = leerEntero();
      vendedor = buscarAsociado(*listaAsociados, cod, NULL);
    } else if (op == 2) {
      char nom[50];
      printf("Nombre del vendedor: ");
      leerCadena(nom, 50);
      vendedor = buscarAsociado(*listaAsociados, -1, nom);
    } else {
      printf("[!] Opcion invalida.\n");
      pausar_y_limpiar();
      continue;
    }

    if (!vendedor) {
      printf("[!] Vendedor no encontrado.\n");
      pausar_y_limpiar();
      continue;
    }

    printf("[i] Vendedor seleccionado: %s (Cod: %d)\n", vendedor->nombre,
           vendedor->codigo);
    pausar_y_limpiar();

    int subop = -1;
    while (subop != 0) {
      limpiar_pantalla();
      printf("--- VENTAS | Vendedor: %s (Cod: %d) ---\n", vendedor->nombre,
             vendedor->codigo);
      printf("1. Agregar venta\n2. Consultar por numero de operacion\n"
             "3. Eliminar venta\n4. Mostrar ventas entre fechas\n"
             "5. Cambiar vendedor\n0. Volver\nOpcion: ");
      subop = leerEntero();
      limpiar_pantalla();

      if (subop == 1)
        agregarVenta(*listaAsociados, vendedor, listaProductos);
      else if (subop == 2)
        consultarVenta(vendedor, listaProductos);
      else if (subop == 3)
        eliminarVenta(vendedor);
      else if (subop == 4)
        mostrarVentasRango(vendedor, listaProductos);
      else if (subop == 5) {
        guardarVentas(*listaAsociados);
        break;
      } else if (subop != 0)
        printf("[!] Opcion invalida.\n");
    }
    if (subop == 0) {
      guardarVentas(*listaAsociados);
      op = 0;
    }
  }
}
