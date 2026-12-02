# 📦 Sistema de Gestión de Productos

Sistema de gestión de productos desarrollado en **C++**, como práctica de programación procedural.

El proyecto permite administrar un catálogo de productos mediante archivos binarios, incorporando operaciones de carga, consulta, eliminación, actualización y ordenamiento de registros.

Además, realiza conversiones de precios desde pesos chilenos a pesos argentinos, aplicando un porcentaje adicional sobre el precio de costo.

---

## ⚙️ Funcionalidades

El programa cuenta con un menú principal que permite realizar las siguientes operaciones:

| Opción | Funcionalidad | Descripción |
|:---:|---|---|
| 1 | Agregar productos | Permite ingresar nuevos productos al archivo. |
| 2 | Ver productos | Muestra los productos almacenados. |
| 3 | Eliminar productos | Elimina productos mediante su ID. |
| 4 | Actualizar productos | Modifica el precio y el porcentaje de ganancia. |
| 5 | Salir | Finaliza la ejecución del programa. |

## 💰 Conversión de precios

El sistema realiza automáticamente la conversión de precios utilizando un factor definido mediante una constante.

```cpp
#define A 1.70
```

**Cálculos realizados:**

- **Precio de costo:** precio chileno × factor de conversión.
- **Precio total:** precio de costo + porcentaje de ganancia.

El factor de conversión puede modificarse desde el código fuente.

## 🔄 Ordenamiento de productos

Cada vez que se agregan productos, el sistema ejecuta un proceso de ordenamiento.

Se utiliza el algoritmo **Bubble Sort optimizado**, organizando los productos de menor a mayor según su ID.

El procedimiento incluye:

1. Apertura del archivo binario.
2. Obtención de la cantidad de registros mediante `fseek()` y `ftell()`.
3. Reserva dinámica de memoria mediante `malloc()`.
4. Lectura de los registros con `fread()`.
5. Ordenamiento de los productos.
6. Escritura de los registros ordenados con `fwrite()`.
7. Liberación de memoria mediante `free()`.

## 🗂️ Estructura de datos

El proyecto utiliza un registro denominado `Producto`:

```cpp
typedef struct {
    int idProducto;
    char nombre_producto[60];
    float precio;
    float precio_costo;
    float precio_total;
    float porcentaje;
} Producto;
```

| Campo | Descripción |
|---|---|
| `idProducto` | Identificador del producto. |
| `nombre_producto` | Nombre del producto. |
| `precio` | Precio original en pesos chilenos. |
| `precio_costo` | Precio convertido a pesos argentinos. |
| `precio_total` | Precio final con el porcentaje adicional. |
| `porcentaje` | Porcentaje de ganancia aplicado. |

## 💾 Archivos binarios

La información se almacena utilizando archivos binarios, permitiendo conservar los registros entre ejecuciones.

| Archivo | Función |
|---|---|
| `LASHORACIAS.dat` | Almacena los productos. |
| `LASHORACIASACT.dat` | Archivo auxiliar utilizado durante la eliminación de registros. |

### Operaciones con archivos

Se utilizan las siguientes funciones:

- `fopen()`: apertura de archivos.
- `fread()`: lectura de registros.
- `fwrite()`: escritura de registros.
- `fseek()`: desplazamiento dentro del archivo.
- `ftell()`: obtención de la posición actual.
- `rewind()`: regreso al inicio del archivo.
- `fclose()`: cierre de archivos.
- `remove()`: eliminación de archivos.
- `rename()`: cambio de nombre de archivos.

## 🛠️ Tecnologías y conceptos aplicados

**Lenguaje:** C++

**Bibliotecas utilizadas:**
- `stdio.h`
- `stdlib.h`
- `string.h`

**Conceptos de programación:**

- Programación procedural.
- Modularización mediante funciones.
- Estructuras (`struct`).
- Parámetros por referencia.
- Manejo de archivos binarios.
- Memoria dinámica.
- Algoritmos de ordenamiento.
- Manipulación de registros.

## ▶️ Instalación y ejecución

### Requisitos

- Compilador compatible con C++ (G++).
- Git (opcional, para clonar el repositorio).

### Clonar el repositorio

```bash
git clone https://github.com/arissyacante123/Carga-de-productos.git
```

### Compilar

```bash
g++ Productos.cpp -o Productos
```

### Ejecutar

**Windows:**
```bash
Productos.exe
```

**Linux:**
```bash
./Productos
```

## 🚀 Posibles mejoras

- Validación de códigos de productos duplicados.
- Control de valores ingresados.
- Búsqueda de productos por nombre.
- Incorporación de reportes y estadísticas.
- Configuración del tipo de cambio.
- Mejoras en el manejo de errores de archivos.

---

## 👨‍💻 Autor

**Arístides Yacante**

Estudiante de Ciencias de la Computación.

Proyecto desarrollado con fines educativos para aplicar conceptos de programación procedural, estructuras de datos y manejo de archivos binarios.

---
**Estado:** En desarrollo.