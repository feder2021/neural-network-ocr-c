# Red neuronal multicapa en C para reconocimiento de caracteres (OCR)

*[Read this in English](README.md)*

[![CI](https://github.com/feder2021/neural-network-ocr-c/actions/workflows/ci.yml/badge.svg)](https://github.com/feder2021/neural-network-ocr-c/actions/workflows/ci.yml)

Biblioteca de redes neuronales multicapa escrita en C99, sin dependencias externas, y dos programas que la usan: uno entrena la red con una tipografía y el otro lee el texto de una imagen.

La teoría, el diseño y las pruebas están en [Informe.md](Informe.md) (también en [PDF](Informe.pdf)).

## Qué hace

- Construye una red con cualquier cantidad de capas y de neuronas. Cada capa usa una función de activación a elección: sigmoidea, ReLU, identidad o tangente hiperbólica.
- La entrena con retropropagación del error (*backpropagation*) a partir de una tipografía monoespaciada en un BMP monocromo.
- Guarda y recupera la red en un archivo binario, así el entrenamiento puede continuarse.
- Reconoce el texto de una imagen BMP monocroma, carácter por carácter.

## Estructura

```
libs/              TDAs compartidos: matriz, imagen, tipografía y red neuronal
Tipografias/       una carpeta por tipografía, con su .txt, su .bmp y la red entrenada (.bin)
Resultados/        registros de los ensayos (entrenamiento, reconocimiento, Valgrind y prueba de gradiente)
Pruebas/           prueba de gradiente numérico de la retropropagación (gradiente.c y Makefile)
Entrenamiento/     programa entrenar (entrenar.c y Makefile)
Procesamiento/     programa procesar (procesar.c y Makefile)
Imagenes/          diagramas del informe
Informe.md         informe técnico
```

Los tipos abstractos de datos (TDA) son cuatro:

| TDA | Archivo | Función |
| :-- | :------ | :------ |
| `matriz_t` | `libs/matriz.c` | Matriz dinámica de `float`: producto, extensión con sesgo, función por elemento, lectura y escritura binaria |
| `imagen_t` | `libs/imagen.c` | Lee BMP monocromos de 1 bit y entrega sus píxeles |
| `tipografia_t` | `libs/tipografia.c` | Lee el `.txt` de la tipografía, extrae cada carácter de la imagen y codifica o decodifica la salida de la red |
| `redNeuronal_t` | `libs/redNeuronal.c` | Capas, pesos y activaciones: evaluar, retropropagar, guardar y cargar |

## Requisitos

- Compilador C con soporte de C99 (GCC).
- `make`.
- Opcional: Valgrind, para revisar fugas de memoria.

## Compilar

Cada programa se compila por separado, con `-Wall -Werror -std=c99 -pedantic`:

```sh
cd Entrenamiento && make      # genera ./entrenar
cd ../Procesamiento && make   # genera ./procesar
```

`make clean` borra los objetos y el ejecutable de esa carpeta.

Con MinGW en Windows, las versiones antiguas de `printf` no reconocen `%zu` y `-Werror` detiene la compilación. Se resuelve agregando `-D__USE_MINGW_ANSI_STDIO=1` a `CFLAGS`.

## Formato de una tipografía

Una tipografía son tres archivos con el mismo nombre base:

| Archivo | Contenido |
| :------ | :-------- |
| `nombre.txt` | Primera línea: cantidad de caracteres, ancho y alto en píxeles (`36 24 45`). Luego un número de clase por carácter y, por último, una línea con la representación de cada clase |
| `nombre.bmp` | BMP monocromo de 1 bit con todos los caracteres en una sola fila, uno detrás del otro |
| `nombre.bin` | Red entrenada. Lo crea `entrenar` |

El número de entradas de la red es ancho × alto. El número de salidas es la cantidad de representaciones del `.txt`.

## Entrenar

```sh
./entrenar <tipografia> <iteraciones> <eta>
```

- `tipografia`: ruta sin extensión, por ejemplo `../Tipografias/alfabeto/alfabeto`.
- `iteraciones`: cantidad de pasadas completas por todos los caracteres.
- `eta`: grado de aprendizaje.

Si `nombre.bin` no existe, el programa pregunta por la configuración de la red:

```
Numero de capas: 5
Numero de neuronas para la capa I^1: 36
Numero de neuronas para la capa I^2: 35
Numero de neuronas para la capa I^3: 30
Activaciones: 0 -> Sigmoidea, 1 -> ReLU, 2 -> Identidad, 3 -> Tanh
Activación para la capa I^0 -> I^1: 0
...
```

El número de capas incluye la entrada y la salida, y debe ser al menos 3. Las neuronas de entrada y de salida se fijan según la tipografía. Hay una activación por cada paso entre capas, es decir, una menos que la cantidad de capas.

El `.bin` se guarda junto al `.txt` y al `.bmp`, en la carpeta de la tipografía, y `procesar` lo lee de ahí: no hay que copiarlo.

Si `nombre.bin` ya existe, la red se carga y el entrenamiento continúa desde ese punto. En cada iteración se imprime el error cuadrático total `L`. Al terminar, la red se guarda en `nombre.bin`.

Ejemplo:

```sh
cd Entrenamiento
./entrenar ../Tipografias/patentes/patentes 20 0.001
```

## Procesar una imagen

```sh
./procesar <tipografia> <imagen>
```

- `tipografia`: ruta sin extensión de la tipografía ya entrenada (usa `.txt` y `.bin`).
- `imagen`: ruta del BMP a leer, sin extensión. El programa agrega `.bmp`.

La imagen debe estar formada por una grilla de caracteres del tamaño de la tipografía. El texto reconocido se escribe por la salida estándar.

Ejemplo con las muestras incluidas:

```sh
cd Procesamiento
./procesar ../Tipografias/alfabeto/alfabeto ../Tipografias/alfabeto/quijote
```

## Pruebas

`Pruebas/gradiente.c` compara, para cada peso de la red, el gradiente que calcula `retropropagar` con una diferencia finita del error. Cubre redes de 3 y 4 capas con sigmoidea, tanh, ReLU e identidad, y termina con código 0 si todos los casos coinciden:

```sh
cd Pruebas
make test
```

## Otras utilidades

La biblioteca de `libs/` no depende de las imágenes: la red recibe y devuelve vectores de números (`matriz_t`), y las capas, las neuronas y las activaciones se eligen libremente. Solo los programas `entrenar` y `procesar` están atados a los caracteres. Con otro código que convierta los datos en vectores normalizados, la misma red puede clasificar filas de una tabla de medidas o, con activación de identidad en la salida, estimar un valor continuo. Estos usos no se probaron en este repositorio.

## Resultados

Ensayos en Ubuntu 22.04 (WSL 2), GCC 11.4.0. Una capa oculta, sigmoidea, una sola corrida por tipografía:

| Tipografía | Neuronas ocultas | Iteraciones | Tiempo | Resultado |
| :--------- | ---------------: | ----------: | -----: | :-------- |
| `aaññ` | 10 | 3000 | 0,6 s | 4 de 4 |
| `alfabeto` | 50 | 2000 | 54 s | 88 de 88, y 400 de 400 en un texto de 8 renglones |
| `patentes` | 40 | 2000 | 70 s | 50 de 50 patentes |
| `patentes_viejas` | 40 | 2000 | 22 s | 50 de 50 patentes |
| `mnist` | 30 | 60 | 30 s | 995 de 1000 dígitos de entrenamiento (99,5 %); 214 de 250 dígitos no vistos (85,6 %) |

<p align="center"><img src="Imagenes/4.2_Entrenamiento/curvas_error.png" alt="Error por iteración en el entrenamiento de las cinco tipografías" width="720"></p>

Las imágenes de prueba de las tipografías de letras usan los mismos dibujos que el entrenamiento, así que esos resultados comprueban la lectura de la imagen y no la generalización. Solo `mnist` se midió con datos nuevos. Detalles, limitaciones y defectos corregidos en el capítulo 4 y 5 del [informe](Informe.md). Los registros están en [Resultados/](Resultados/).

## Licencia

El código está bajo licencia MIT. Ver [LICENSE](LICENSE).

Las tipografías de ejemplo de la carpeta `Tipografias/` (imágenes y una fuente) no están cubiertas por la licencia MIT. Cada una tiene su propio origen y sus propias condiciones, que se detallan en [Tipografias/README.md](Tipografias/README.md).

© 2026 Federico Romero.
