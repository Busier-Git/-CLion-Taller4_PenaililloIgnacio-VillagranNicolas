# Sistema de Censura de Imágenes

## Descripción del proyecto

Este proyecto implementa un sistema de censura de imágenes que permite seleccionar regiones rectangulares específicas de una fotografía y aplicarles efectos de censura mediante procesamiento paralelo con hilos [file:2]. El sistema divide la región seleccionada en subregiones que son procesadas concurrentemente, permitiendo aplicar el efecto de pixelado en imágenes [file:2][file:5].

## Librerías utilizadas

### stb_image y stb_image_write
**Rol**: Manejo de carga, manipulación y guardado de imágenes en formatos PNG y JPG [file:2].

**Justificación**: Se eligió stb_image por ser una librería header-only ligera y sin dependencias externas, lo que facilita su integración en el proyecto [file:2]. Permite cargar imágenes en memoria como arrays de píxeles RGB/RGBA y escribir imágenes procesadas en formatos comunes, cumpliendo perfectamente con los requerimientos del taller sin agregar complejidad innecesaria [file:1][file:5].

### std::thread (C++ Standard Library)
**Rol**: Implementación de procesamiento paralelo mediante hilos [file:5].

**Justificación**: La biblioteca estándar de C++ proporciona soporte nativo para multithreading, permitiendo crear hilos independientes para procesar cada subregión de manera concurrente [file:5]. Se utiliza `std::mutex` para garantizar acceso seguro a la imagen compartida entre hilos [file:5].

## Instrucciones de instalación y ejecución

### Requisitos previos
- CLion (versión 2020 o superior) o Visual Studio 2022/2026
- Compilador compatible con C++11 o superior (GCC, Clang, MSVC)

### Instalación

1. **Clonar o descargar el repositorio**

2. **Preparar las librerías**
   - Los archivos `stb_image.h` y `stb_image_write.h` ya están incluidos en el proyecto
   - No se requiere instalación adicional de dependencias

### Compilación y ejecución en CLion

1. Abrir CLion y seleccionar "Open Project"
2. Navegar hasta la carpeta del proyecto y abrirla
3. CLion detectará automáticamente el archivo CMakeLists.txt
4. Hacer clic en el botón "Build" (martillo) o presionar Ctrl+F9
5. Hacer clic en el botón "Run" (triángulo verde) o presionar Shift+F10

### Compilación y ejecución en Visual Studio

1. Abrir Visual Studio y seleccionar "Abrir un proyecto o solución"
2. Seleccionar el archivo .sln del proyecto
3. Compilar el proyecto con Ctrl+Shift+B
4. Ejecutar con F5 o Ctrl+F5 (sin depuración)

### Uso del programa

1. Al iniciar, el programa solicita la ruta de la imagen a procesar
2. Ingresa las coordenadas y dimensiones de la región a censurar:
   - **x**: coordenada horizontal inicial
   - **y**: coordenada vertical inicial
   - **ancho**: extensión horizontal del rectángulo
   - **alto**: extensión vertical del rectángulo
3. Selecciona el número de subregiones (2 o 4)
4. El sistema procesará la censura en paralelo y guardará la imagen resultante

## Estructura de carpetas

**Descripción de componentes**:
- **main.cpp**: Inicializa la vista y ejecuta el programa [file:3]
- **Sistema**: Coordina la carga de imágenes, división en subregiones y ejecución de hilos [file:4][file:5]
- **Vista**: Maneja la interacción con el usuario mediante consola
- **Imagen**: Encapsula operaciones de carga, guardado y manipulación de píxeles [file:1]
- **Subregion**: Representa una porción rectangular de la imagen y aplica efectos de censura

## Funcionamiento del programa

### Flujo del usuario

1. **Carga de imagen**: El usuario proporciona la ruta de una imagen PNG o JPG que será procesada por el sistema [file:2][file:5]

2. **Selección de zona**: El programa solicita cuatro valores enteros que definen el rectángulo a censurar dentro de la imagen [file:2][file:5]:
   - Coordenada x (horizontal) de inicio
   - Coordenada y (vertical) de inicio
   - Ancho del área seleccionada
   - Alto del área seleccionada

3. **División en subregiones**: El sistema divide automáticamente el rectángulo seleccionado en 2 o 4 subregiones de igual tamaño, según la configuración elegida [file:2][file:5]

4. **Procesamiento paralelo**: Se crea un hilo independiente para cada subregión, permitiendo que la censura se aplique simultáneamente en diferentes áreas [file:5]

5. **Generación del resultado**: Una vez que todos los hilos completan su trabajo, el sistema une las subregiones procesadas y genera la imagen censurada final [file:2][file:5]

6. **Guardado**: La imagen resultante se guarda en disco en formato PNG o JPG, lista para ser visualizada [file:2][file:5]

## Algoritmo de censura

### Pixelado
El método de pixelado agrupa píxeles adyacentes en bloques cuadrados, calculando el color promedio de todos los píxeles dentro de cada bloque [file:1]. Este promedio se aplica uniformemente a todos los píxeles del bloque, creando el característico efecto de mosaico que reduce significativamente el nivel de detalle visible en la región [file:1][file:5].

**Lógica general**:
- Dividir la subregión en bloques de tamaño configurable (ej. 10x10 píxeles)
- Para cada bloque, calcular el promedio de los valores RGB
- Asignar el color promedio a todos los píxeles del bloque

## Sincronización de hilos

El sistema utiliza un mutex global (`mutex_imagen`) para garantizar que el acceso a los datos de la imagen sea thread-safe [file:5]. Cada hilo adquiere el lock antes de procesar su subregión, evitando condiciones de carrera y garantizando la integridad de los datos [file:5].

## Autores

- Ignacio Peñailillo
- Nicolas Villagran

Universidad Católica del Norte - Estructura de Datos - II-2025

