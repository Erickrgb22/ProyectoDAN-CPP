# Sistema de Control DIRVEN

Sistema de gestión de asociados, productos y ventas para el control de inventarios y operaciones comerciales.

Universidad Católica Andrés Bello — Facultad de Ingeniería  
Algoritmos y Estructuras de Datos

**Integrantes:**
- Espinoza, Daniel
- Mejías, Eliezer

---

## Compilación

**Linux / macOS:**
```bash
g++ -o main main.cpp utils.cpp productos.cpp asociados.cpp ventas.cpp
g++ -o main *.cpp
```

**Windows (MSVC):**
```bash
cl main.cpp utils.cpp productos.cpp asociados.cpp ventas.cpp
```

**Ejecutar:**
```bash
./main          # Linux/macOS
main.exe        # Windows
```

---

## Estructura del proyecto

```
├── main.cpp           Punto de entrada, menú principal
├── utils.h / .cpp     Structs (Sventa, Sproducto, Sasociado) y utilidades
├── productos.h / .cpp CRUD de productos con persistencia
├── asociados.h / .cpp CRUD de asociados (vendedores) con persistencia
├── ventas.h / .cpp    Módulo de ventas y persistencia
├── productos.txt      Archivo de datos de productos
├── asociados.txt      Archivo de datos de asociados
├── ventas.txt         Archivo de datos de ventas
└── reportes.h / .cpp  (placeholder para futuros reportes)
```

---

## Estructuras de datos

| Estructura | Tipo | Descripción |
|------------|------|-------------|
| `Sproducto` | Lista enlazada (`psig`) | Productos del inventario |
| `Sasociado` | Lista enlazada (`pnext`) | Asociados/vendedores |
| `Sventa` | Lista enlazada anidada (`Sasociado→pventas→Sventa`) | Ventas por asociado |

---

## Funcionalidades

### 1. Asociados
- Agregar (código, nombre, dirección, teléfono con validación ≥11 dígitos)
- Buscar por código o nombre
- Modificar campo individual o todos
- Eliminar
- Listar todos

### 2. Productos
- Agregar (código, nombre, marca, descripción, precio)
- Buscar por código o nombre
- Modificar campo individual o todos
- Eliminar
- Listar todos

### 3. Ventas
- Seleccionar vendedor (por código o nombre)
- Agregar venta (busca producto por código/nombre, precio del registro, fecha default = hoy)
- Consultar por número de operación
- Eliminar por número de operación
- Mostrar ventas entre dos fechas (validación DD/MM/AAAA con `<ctime>`)
- Cambiar vendedor / volver al menú principal

---

## Formato de archivos de datos

**productos.txt** (5 líneas por registro):
```
código
nombre
marca
descripción
precio
```

**asociados.txt** (4 líneas por registro):
```
código
nombre
dirección
teléfono
```

**ventas.txt** (6 líneas por registro):
```
num_operación
código_asociado
código_producto
cantidad
precio_unitario
fecha (DD/MM/AAAA)
```
