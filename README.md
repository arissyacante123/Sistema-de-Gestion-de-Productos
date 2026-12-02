📦 Sistema de Gestión de Productos

📋 Descripción

Este proyecto consiste en un sistema de gestión de productos desarrollado como práctica de programación procedural.

El programa permite administrar un catálogo de productos mediante un archivo binario, ofreciendo funcionalidades para agregar, visualizar, eliminar y actualizar productos.

Además, incorpora un sistema de conversión de precios desde moneda chilena a pesos argentinos, aplicando un porcentaje adicional sobre el precio de costo.

Los productos se almacenan en un archivo binario (LASHORACIAS.dat), permitiendo conservar la información entre ejecuciones del programa.

⚙️ Funcionalidades

El sistema cuenta con un menú principal que permite realizar las siguientes operaciones:

1. Agregar productos

Permite ingresar nuevos productos solicitando los siguientes datos:

ID del producto.

Nombre del producto.

Precio en moneda chilena.

Porcentaje de ganancia.

El sistema calcula automáticamente:

Precio de costo: conversión del precio chileno a pesos argentinos.

Precio total: precio de costo más el porcentaje de ganancia.

Los productos se almacenan en un archivo binario.

2. Ver productos

Permite visualizar todos los productos almacenados en el archivo.

Se muestran los siguientes datos:

Código del producto.

Nombre.

Precio de costo.

Precio total.

3. Eliminar productos

Permite eliminar un producto mediante su código identificador (ID).

Para realizar esta operación se utiliza un archivo auxiliar:

Se abre el archivo original en modo lectura.

Se leen los registros uno por uno.

Se copian al archivo auxiliar todos los productos cuyo ID sea diferente al solicitado.

Si se encuentra el producto, se elimina el archivo original.

Se renombra el archivo auxiliar con el nombre del archivo original.

4. Actualizar productos

Permite modificar el precio y el porcentaje de ganancia de un producto existente.

El usuario ingresa el ID del producto y los nuevos valores.

El programa:

Busca el producto dentro del archivo.

Actualiza el precio y el porcentaje.

Recalcula automáticamente el precio de costo y el precio total.

Sobrescribe el registro actualizado en el archivo original.

💰 Conversión de precios

El programa utiliza un factor de conversión definido mediante una constante:

#define A 1.70

El cálculo se realiza de la siguiente manera:

Precio de costo:

Precio de costo = Precio chileno × 1.70

Precio total:

Precio total = Precio de costo + (Precio de costo × Porcentaje / 100)

El factor de conversión puede modificarse desde la constante A.

🧠 Conceptos de programación aplicados

Durante el desarrollo se utilizan diferentes conceptos de programación procedural:

Concepto

Aplicación

Estructuras (struct)

Definición del registro Producto.

Funciones

Modularización del programa.

Parámetros por referencia

Modificación de variables y registros.

Archivos binarios

Almacenamiento persistente de productos.

fopen()

Apertura de archivos.

fread()

Lectura de registros.

fwrite()

Escritura de registros.

fseek()

Desplazamiento dentro del archivo.

ftell()

Obtención de la posición actual del archivo.

rewind()

Regreso al inicio del archivo.

remove()

Eliminación de archivos.

rename()

Cambio de nombre de archivos.

malloc()

Reserva dinámica de memoria para el ordenamiento.

free()

Liberación de memoria dinámica.

Ordenamiento Burbuja

Ordenamiento de productos por ID.

strcmp() / strcspn()

Funciones de manipulación de cadenas (esta última se utiliza para limpiar el salto de línea).

🔢 Ordenamiento de productos

Cada vez que se agregan productos, el sistema ejecuta una función de ordenamiento.

Se utiliza el algoritmo Bubble Sort (ordenamiento burbuja) con una optimización mediante una variable de control y una cota de recorrido.

El procedimiento es:

Se abre el archivo binario.

Se calcula la cantidad de registros utilizando fseek() y ftell().

Se reserva memoria dinámica para almacenar los productos.

Se leen todos los registros del archivo.

Se ordenan de menor a mayor según su ID.

Se sobrescribe el archivo original con los registros ordenados.

Se libera la memoria dinámica.

🗂️ Estructura del registro

El sistema utiliza la siguiente estructura:

typedef struct {
    int idProducto;
    char nombre_producto[60];
    float precio;
    float precio_costo;
    float precio_total;
    float porcentaje;
} Producto;

Descripción de los campos

Campo

Tipo

Descripción

idProducto

int

Identificador único del producto.

nombre_producto

char[60]

Nombre del producto.

precio

float

Precio original en moneda chilena.

precio_costo

float

Precio convertido a pesos argentinos.

precio_total

float

Precio final con porcentaje adicional.

porcentaje

float

Porcentaje de ganancia aplicado.

💾 Archivos utilizados

El programa trabaja con dos archivos binarios:

LASHORACIAS.dat: archivo principal donde se almacenan los productos.

LASHORACIASACT.dat: archivo auxiliar utilizado durante la eliminación de registros.

🛠️ Tecnologías utilizadas

Lenguaje: C++ (el código utiliza referencias mediante &).

Biblioteca estándar de entrada y salida: stdio.h.

Biblioteca de manipulación de cadenas: string.h.

Biblioteca de gestión de memoria dinámica: stdlib.h.

Almacenamiento mediante archivos binarios.

▶️ Ejecución del programa

Para compilar el programa se puede utilizar un compilador compatible con C++.

Por ejemplo, utilizando GCC/G++:

g++ main.cpp -o gestion_productos

Para ejecutar:

Windows:

gestion_productos.exe

Linux:

./gestion_productos

🚀 Posibles mejoras futuras

Validación de códigos duplicados.

Control de valores negativos en precios y porcentajes.

Incorporación de búsqueda de productos por nombre.

Incorporación de reportes de productos.

Actualización del tipo de cambio mediante un valor configurable.

Mejoras en el manejo de errores de archivos.

👨‍💻 Autor

Proyecto desarrollado como práctica de programación procedural, aplicando estructuras, modularización, archivos binarios, ordenamiento y manipulación de registros.

Estado del proyecto: En desarrollo.