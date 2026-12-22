<div align="center">

# Red neuronal multicapa en C para reconocimiento de caracteres

#### Informe técnico

Autor: Federico Romero<br>
Fecha: 22/12/2026<br>
Repositorio: [neural-network-ocr-c](https://github.com/feder2021/neural-network-ocr-c)

© 2026 Federico Romero.

</div>

---

## Resumen

Se implementó en lenguaje C una biblioteca de redes neuronales multicapa y dos programas que la usan. El primero entrena la red con una tipografía monoespaciada almacenada en una imagen BMP monocroma. El segundo lee una imagen con texto y lo imprime. El diseño se organizó en cuatro tipos abstractos de datos (TDA): matriz, imagen, tipografía y red neuronal. La red admite cualquier cantidad de capas y cuatro funciones de activación, y se entrena por retropropagación del error. Se entrenaron cinco tipografías en entre 0,6 s y 70 s. En las tipografías de letras y dígitos, la red reconoció todos los caracteres de las imágenes de prueba, que en su mayoría eran idénticas a las del entrenamiento. Con dígitos de MNIST acertó el 99,5 % de los 1000 usados para entrenar y el 85,6 % (214 de 250) de los no vistos.

## Registro de versiones

La Tabla 0.1 documenta las versiones del proyecto, con los cambios importantes del código y la fecha de cada una.

Tabla 0.1. Registro de versiones del proyecto.

| Revisión | Cambios realizados | Fecha |
| :------- | :----------------- | :---- |
| 0.1 | Versión original del código: biblioteca de red neuronal y programas de entrenamiento y reconocimiento. Se terminó de escribir en esta fecha. | 05/12/2024 |
| 0.2 | Publicación del código en este repositorio. Corrección del buffer que descarta el relleno de las filas en la lectura de BMP. | 21/12/2026 |
| 0.3 | Corrección del orden de actualización de los pesos en la retropropagación y alta de la prueba de gradiente numérico (sección 4.7). Se reentrenan las cinco redes. | 22/12/2026 |
| 1.0 | Versión final: redacción del informe y de los README, y retiro de las tipografías de ejemplo de los archivos sin permiso de redistribución. | 22/12/2026 |

## Índice

1. [Introducción general](#1-introducción-general)
   - [1.1 Necesidad](#11-necesidad)
   - [1.2 Objetivos](#12-objetivos)
   - [1.3 Alcance](#13-alcance)
2. [Introducción específica](#2-introducción-específica)
   - [2.1 Requisitos](#21-requisitos)
   - [2.2 Casos de uso](#22-casos-de-uso)
   - [2.3 Fundamento teórico](#23-fundamento-teórico)
   - [2.4 Componentes y tecnologías](#24-componentes-y-tecnologías)
3. [Diseño e implementación](#3-diseño-e-implementación)
   - [3.1 Formatos de archivo](#31-formatos-de-archivo)
   - [3.2 Arquitectura del software](#32-arquitectura-del-software)
   - [3.3 Los TDA y sus roles](#33-los-tda-y-sus-roles)
   - [3.4 Programa de entrenamiento](#34-programa-de-entrenamiento)
   - [3.5 Programa de reconocimiento](#35-programa-de-reconocimiento)
   - [3.6 Compilación y uso](#36-compilación-y-uso)
4. [Ensayos y resultados](#4-ensayos-y-resultados)
5. [Conclusiones](#5-conclusiones)
6. [Uso de herramientas de IA](#6-uso-de-herramientas-de-ia)
7. [Bibliografía](#7-bibliografía)

---

## 1. Introducción general

### 1.1 Necesidad

Reconocer caracteres impresos en una imagen es un problema clásico que se puede resolver con una red neuronal. Las bibliotecas actuales ocultan el funcionamiento interno, y eso dificulta entender qué ocurre en cada paso. Este trabajo construyó la red desde cero, con memoria dinámica y sin bibliotecas de terceros, para que cada operación pueda leerse y verificarse.

### 1.2 Objetivos

- Implementar una red neuronal multicapa con cantidad configurable de capas, de neuronas y de funciones de activación.
- Entrenarla con el algoritmo de retropropagación del error.
- Guardar la red en disco y retomar el entrenamiento más tarde.
- Reconocer el texto de una imagen BMP monocroma a partir de una tipografía monoespaciada.
- Compilar con `-Wall -Werror -std=c99 -pedantic` y sin fugas de memoria.

### 1.3 Alcance

Incluye:
- La biblioteca de TDA (`matriz_t`, `imagen_t`, `tipografia_t`, `redNeuronal_t`).
- El programa `entrenar` y el programa `procesar`.
- Ejemplos de tipografías: alfabeto, números y letras de patentes, y dígitos de MNIST [6], [7].

No incluye:
- Reconocimiento de tipografías no monoespaciadas.
- Imágenes en escala de grises o en color.
- Detección o segmentación automática de los caracteres. El texto debe estar alineado en una grilla.
- Entrenamiento por lotes, optimizadores adaptativos o aceleración por hardware.

---

## 2. Introducción específica

### 2.1 Requisitos

Tabla 2.1. Requisitos del sistema.

| Id | Nombre | Descripción |
| :-- | :----- | :---------- |
| RF1 | Configurar la red | Elegir cantidad de capas (al menos 3), neuronas por capa oculta y activación de cada capa |
| RF2 | Entrenar | Ejecutar un número dado de iteraciones con un grado de aprendizaje dado e informar el error de cada una |
| RF3 | Persistir | Guardar la red en un `.bin` y retomar el entrenamiento desde él |
| RF4 | Leer BMP | Leer imágenes BMP monocromas de 1 bit |
| RF5 | Reconocer | Imprimir el texto de una imagen usando una red entrenada |
| RNF1 | Compilación | Sin errores ni advertencias con `-Wall -Werror -std=c99 -pedantic` |
| RNF2 | Memoria | Sin fugas ni accesos inválidos según Valgrind |
| RNF3 | Portabilidad | Lectura de BMP independiente del orden de bytes de la plataforma |

### 2.2 Casos de uso

Caso de uso 1. Entrenar una red nueva.

| Campo | Descripción |
| :---- | :---------- |
| Actor | Usuario |
| Objetivo | Obtener una red entrenada para una tipografía |
| Precondiciones | Existen `nombre.txt` y `nombre.bmp`. No existe `nombre.bin` |
| Flujo principal | 1. Ejecuta `entrenar nombre iteraciones eta`. 2. Ingresa capas, neuronas y activaciones. 3. El programa imprime el error de cada iteración. 4. El programa guarda `nombre.bin` |
| Flujos alternativos | Falta un archivo: el programa informa cuál y termina. Menos de 3 capas: el programa vuelve a preguntar. El BMP no es monocromo: el programa termina con un mensaje |
| Postcondiciones | Existe `nombre.bin` con la red entrenada |

Caso de uso 2. Continuar un entrenamiento.

| Campo | Descripción |
| :---- | :---------- |
| Actor | Usuario |
| Objetivo | Seguir entrenando una red ya guardada |
| Precondiciones | Existe `nombre.bin` |
| Flujo principal | 1. Ejecuta `entrenar nombre iteraciones eta`. 2. El programa carga la red. 3. Entrena las iteraciones pedidas. 4. Sobrescribe `nombre.bin` |
| Flujos alternativos | El `.bin` no puede leerse: el programa termina con un mensaje |
| Postcondiciones | `nombre.bin` contiene los pesos actualizados |

Caso de uso 3. Reconocer texto.

| Campo | Descripción |
| :---- | :---------- |
| Actor | Usuario |
| Objetivo | Obtener como texto el contenido de una imagen |
| Precondiciones | Existen `nombre.txt` y `nombre.bin`, y la imagen BMP |
| Flujo principal | 1. Ejecuta `procesar nombre imagen`. 2. El programa carga la red. 3. Recorre la grilla de caracteres. 4. Imprime el carácter más activado de cada celda |
| Flujos alternativos | Falta un archivo o el formato es inválido: el programa informa y termina |
| Postcondiciones | El texto reconocido queda en la salida estándar |

### 2.3 Fundamento teórico

#### 2.3.1 La neurona

Una neurona suma las señales de la capa anterior, cada una multiplicada por un peso, y aplica una función de activación. La señal de sesgo (*bias*) es una entrada adicional de valor 1 con su propio peso. Si $x_0, \dots, x_{n-1}$ son las entradas, $x_n = 1$ es el sesgo y $w_i$ los pesos:

$$y = f\left(\sum_{i=0}^{n} x_i w_i\right) \qquad (2.1)$$

donde $f$ es la función de activación e $y$ es la salida de la neurona.

#### 2.3.2 Forma matricial

Las neuronas de una capa se conectan con todas las de la siguiente. Los pesos se agrupan en una matriz $W$ con una fila por neurona de entrada (más una del sesgo) y una columna por neurona de salida. Si $I$ es el vector fila de entrada, ya extendido con el valor 1:

$$H = f(IW) \qquad (2.2)$$

Para una red de $N$ capas hay $N-1$ matrices de pesos $W^n$. Llamando $I^0$ a la entrada e $I^{n+1}$ a la salida de la capa $n$:

$$I^{n+1} = f^n\left(I^n W^n\right), \qquad n = 0, \dots, N-2 \qquad (2.3)$$

La salida de la red es $O = I^{N-1}$. Cada capa puede tener una función $f^n$ distinta.

#### 2.3.3 Funciones de activación

Tabla 2.2. Funciones de activación implementadas.

| Función | Expresión | Derivada |
| :------ | :-------- | :------- |
| Sigmoidea | $f(x) = \dfrac{1}{1+e^{-x}}$ | $f'(x) = f(x)\,[1-f(x)]$ |
| ReLU | $f(x) = \max(0, x)$ | $0$ si $x \le 0$, $1$ si $x > 0$ |
| Identidad | $f(x) = x$ | $1$ |
| Tangente hiperbólica | $f(x) = \tanh(x)$ | $f'(x) = 1 - f(x)^2$ |

La sigmoidea mantiene su salida entre 0 y 1 sin importar lo grande que sea la excitación, y modela así la saturación de una neurona. En el código se fijó un límite de 30: para $|x| > 30$ se devuelve 1 o 0 sin calcular la exponencial.

#### 2.3.4 Error

Para medir cuánto se aleja la salida $O$ de la salida deseada $\hat{O}$ se usa el error cuadrático:

$$L = \frac{1}{2} \sum_{i=0}^{N_o - 1} \left(\hat{o}_i - o_i\right)^2 \qquad (2.4)$$

donde $N_o$ es la cantidad de neuronas de salida.

#### 2.3.5 Retropropagación del error

El entrenamiento, según el método de retropropagación del error [1], ajusta cada peso en sentido contrario a la derivada del error respecto de ese peso:

$$w' = w - \eta \, \frac{\partial L}{\partial w} \qquad (2.5)$$

donde $\eta$ es el grado de aprendizaje. Para una sola capa de salida y la sigmoidea se llega, por la regla de la cadena, a:

$$\frac{\partial L}{\partial v_{ij}} = \left[o_j - \hat{o}_j\right]\left[o_j(1-o_j)\right]\left[h_i\right] \qquad (2.6)$$

Para una red de $N$ capas, el cálculo se simplifica definiendo un término de error $\varepsilon(n, j)$ por capa. En la última matriz ($n = N-2$):

$$\varepsilon(n, j) = (o_j - \hat{o}_j)\, f^n(o_j)', \qquad n = N-2 \qquad (2.7)$$

En las demás, el error se propaga hacia atrás:

$$\varepsilon(n, j) = f^n\left(I^{n+1}_j\right)' \sum_{k} w^{n+1}_{jk}\, \varepsilon(n+1, k), \qquad n \ne N-2 \qquad (2.8)$$

Con ese término, la derivada respecto de cada peso es:

$$\frac{\partial L}{\partial w^n_{ij}} = I^n_i \, \varepsilon(n, j) \qquad (2.9)$$

En cada iteración se evalúa la red con un caso de entrenamiento, se calculan los términos $\varepsilon$ desde la salida hacia la entrada y se actualizan todas las matrices con la ecuación 2.5.

#### 2.3.6 Inicialización de los pesos

Los pesos iniciales se sortean con distribución uniforme en $[-x, x]$, con:

$$x = \sqrt{\frac{6}{f + c}} \qquad (2.10)$$

donde $f$ y $c$ son las filas y columnas de la matriz de pesos. Esta es la inicialización de Glorot [2].

#### 2.3.7 De una imagen a una red neuronal

Cada píxel de un carácter es una entrada de la red. Para una tipografía de caracteres de $a \times h$ píxeles hay $a \cdot h$ entradas. Cada clase de carácter es una salida. El valor deseado de la salida es un vector con un 1 en la neurona de la clase correcta y 0 en las demás. Al reconocer, el carácter elegido es el de la neurona más activada.

#### 2.3.8 El formato BMP monocromo

El archivo tiene una cabecera de archivo de 14 bytes, una cabecera de imagen de 40 bytes, una tabla de dos colores de 8 bytes y los píxeles. Los campos de más de un byte se guardan en orden *little-endian*. Los píxeles se empaquetan 8 por byte, y cada fila (*scan line*) se completa con ceros hasta un múltiplo de 4 bytes. Si el alto es positivo, las filas están ordenadas de abajo hacia arriba; si es negativo, de arriba hacia abajo. La especificación del formato general está en [3].

### 2.4 Componentes y tecnologías

- Lenguaje C99. Se eligió por el control explícito de la memoria, que es parte del objetivo del trabajo.
- GCC 11.4.0 y GNU Make 4.3. Se usan para compilar con los *flags* `-Wall -Werror -std=c99 -pedantic`.
- Valgrind 3.18.1, para detectar fugas y accesos inválidos.
- Biblioteca estándar y `libm`. No hay otras dependencias.
- Ubuntu 22.04.3 LTS sobre WSL 2, con VS Code como editor y terminal.

---

## 3. Diseño e implementación

Este trabajo no tiene hardware. El capítulo describe el software.

### 3.1 Formatos de archivo

#### Tipografía (`.txt` y `.bmp`)

Tabla 3.1. Formato del archivo de texto de una tipografía.

| Línea | Contenido |
| :---- | :-------- |
| 1 | Cantidad de caracteres, ancho y alto de cada uno, en píxeles |
| 2 a n+1 | Una línea por carácter con su número de clase |
| siguientes | Una línea por clase con su representación, que puede ocupar varios bytes (por ejemplo, `Ñ`) |

Ejemplo del archivo `aaññ.txt` incluido, con 4 caracteres de 10 × 20 píxeles y 4 clases:

```
4 10 20
0
1
2
3
A
a
Ñ
ñ
```

La imagen BMP correspondiente mide $4 \cdot 10 = 40$ píxeles de ancho y 20 de alto. Los caracteres van en una única fila.

#### Red entrenada (`.bin`)

El archivo se escribe en este orden:

1. Cantidad de capas (`size_t`).
2. Neuronas por capa, incluido el sesgo en todas menos la de salida (`size_t` por capa).
3. Las matrices de las capas, cada una con sus filas, sus columnas y sus `float`.
4. Las matrices de pesos, con el mismo formato.
5. Un identificador de función de activación por cada matriz de pesos (`enum`).

El formato usa `size_t` y `enum` tal como los define la plataforma. Un `.bin` generado en una arquitectura puede no leerse en otra con tamaños distintos.

### 3.2 Arquitectura del software

<p align="center"><img src="Imagenes/3.2_Software/arquitectura.png" alt="Dependencias entre los programas y los TDA" width="420"></p>

Figura 3.1. Dependencias entre los programas y los TDA. Una flecha indica que el origen usa al destino. El diagrama se genera a partir de `Imagenes/3.2_Software/arquitectura.mmd`.

Los cuatro TDA viven en la carpeta `libs/`, compartida por los dos programas. Cada TDA tiene un `.h` con la interfaz pública y un `.c` con la estructura oculta. Los programas solo usan las primitivas del `.h`.

### 3.3 Los TDA y sus roles

#### `matriz_t`

Representa una matriz de `float` como un arreglo de punteros a filas, con las dimensiones guardadas. Es la estructura común: la usan la red, la tipografía y el archivo binario.

Tabla 3.2. Primitivas principales de `matriz_t`.

| Primitiva | Función |
| :-------- | :------ |
| `_matriz_crear`, `_matriz_crear_inicializada` | Construye una matriz sin inicializar o con valores aleatorios (ecuación 2.10) |
| `matriz_destruir` | Libera la memoria |
| `matriz_obtener`, `matriz_setter`, `matriz_filas`, `matriz_columnas` | Acceso a los datos |
| `matriz_extender_columnas` | Agrega una columna de unos: es el sesgo de la entrada |
| `matriz_multiplicar` | Producto matricial $IW$ |
| `matriz_aplicar` | Aplica una función a cada elemento mediante un puntero a función |
| `matriz_escribirBN`, `matriz_leerBN` | Escritura y lectura en binario |

#### `imagen_t`

Guarda el ancho, el alto y los píxeles de un BMP monocromo. La lectura valida la cabecera (`BM`, offset 62, cabecera de 40 bytes) y rechaza lo que no sea monocromo. Los campos de varios bytes se arman byte a byte, de modo que no dependen del orden de bytes de la máquina. La primitiva `imagen_get_pixel` devuelve `false` fuera de los límites.

#### `tipografia_t`

Guarda las dimensiones de los caracteres, la clase de cada uno y las representaciones de cada clase. Hace de puente entre la imagen y la red:

- `matriz_extraer_caracter` toma un carácter de la imagen y lo convierte en una matriz de $1 \times (a \cdot h)$ con 0 o 1 por píxel.
- `codificar_salida` construye el vector deseado, con un 1 en la neurona correcta.
- `decodificar_salida` devuelve el índice de la neurona más activada.

#### `redNeuronal_t`

Contiene las capas, las matrices de pesos, la cantidad de neuronas por capa y un arreglo de punteros a la función de activación de cada capa.

Tabla 3.3. Primitivas principales de `redNeuronal_t`.

| Primitiva | Función |
| :-------- | :------ |
| `redNeuronal_construir` | Crea la red a partir de capas, neuronas y activaciones, con pesos aleatorios |
| `redNeuronal_evaluar` | Propaga una entrada y devuelve la salida (ecuación 2.3) |
| `retropropagar` | Una iteración de entrenamiento: calcula los términos $\varepsilon$ y actualiza los pesos (ecuaciones 2.5 a 2.9) |
| `calcular_error_cuadratico` | Ecuación 2.4 |
| `redNeuronal_guardar`, `redNeuronal_cargar` | Persistencia en `.bin` |
| `redNeuronal_destruir` | Libera la memoria |

La activación de cada capa se guarda como puntero a función. Al guardar la red, el puntero se traduce a un identificador, y al cargarla, el identificador se traduce de nuevo a puntero.

La Figura 3.2 muestra la estructura en memoria para la red de `aaññ`. Cada matriz `pesos[i]` conecta `capas[i]` con `capas[i + 1]`, y `funcion[i]` se aplica al resultado del producto. La última columna de cada matriz de pesos, salvo la de la capa de salida, produce la neurona de sesgo de la capa siguiente. Esa neurona se fija en 1 antes de usarse, de modo que esos pesos no influyen en la salida.

<p align="center"><img src="Imagenes/3.3_TDA/redNeuronal_estructura.png" alt="Estructura en memoria de redNeuronal_t" width="640"></p>

Figura 3.2. Estructura de `redNeuronal_t` para la red de `aaññ`, con 200 entradas, 10 neuronas ocultas y 4 salidas. Las dimensiones incluyen la neurona de sesgo de cada capa, salvo la de salida. El diagrama se genera a partir de `Imagenes/3.3_TDA/redNeuronal_estructura.mmd`.

### 3.4 Programa de entrenamiento

`entrenar.c` hace lo siguiente:

1. Valida los argumentos y arma los nombres `.txt`, `.bmp` y `.bin` a partir del nombre de la tipografía.
2. Lee la tipografía y la imagen.
3. Si no existe el `.bin`, pregunta la configuración y construye la red. Si existe, la carga.
4. Repite las iteraciones pedidas. En cada una recorre todos los caracteres: extrae sus píxeles, evalúa la red, retropropaga el error y acumula $L$.
5. Imprime $L$ al final de cada iteración.
6. Guarda la red y libera la memoria.

La cantidad de entradas y de salidas no se pregunta: se calcula con la tipografía.

### 3.5 Programa de reconocimiento

`procesar.c` carga la tipografía y la red, y recorre la imagen por filas y columnas de caracteres. La cantidad de columnas es el ancho de la imagen dividido por el ancho del carácter, y la de filas es el alto dividido por el alto del carácter. De cada celda extrae los píxeles, evalúa la red y escribe la representación de la neurona más activada.

### 3.6 Compilación y uso

La compilación y el uso están explicados paso a paso en el [README](README.md). En resumen, con la configuración usada para `alfabeto`:

```sh
cd Entrenamiento && make
printf '3\n50\n0\n0\n' | ./entrenar ../Tipografias/alfabeto/alfabeto 2000 0.5

cd ../Procesamiento && make
./procesar ../Tipografias/alfabeto/alfabeto ../Tipografias/alfabeto/quijote
```

Las respuestas del `printf` son la cantidad de capas, las neuronas de la capa oculta y la activación de cada capa (0 es la sigmoidea). La configuración de las cinco tipografías está en la Tabla 4.2.

---

## 4. Ensayos y resultados

Los ensayos se hicieron en Ubuntu 22.04 sobre WSL 2, con VS Code como editor y terminal, GCC 11.4.0, GNU Make y Valgrind 3.18.1. Los tiempos son de un equipo personal y sirven para comparar las tipografías entre sí, no como medida absoluta. Los registros de consola de cada ensayo están en la carpeta [Resultados/](Resultados/).

### 4.1 Compilación

Los dos programas se compilaron con `make` y los *flags* `-g -Wall -Werror -std=c99 -pedantic`. La compilación terminó sin errores ni advertencias.

### 4.2 Entrenamiento

Se entrenó una red por tipografía, con una capa oculta y la sigmoidea en las dos capas. La Tabla 4.2 resume la configuración y el resultado. El error $L$ informado es la suma de la ecuación 2.4 para todos los caracteres de la tipografía en una iteración, calculada con la salida previa a la actualización de los pesos. El tiempo es el total de la ejecución.

Tabla 4.2. Configuración y resultado del entrenamiento.

| Tipografía | Entradas | Neuronas ocultas | Salidas | Iteraciones | $\eta$ | $L$ inicial | $L$ final | Tiempo |
| :--------- | -------: | ---------------: | ------: | ----------: | -----: | ----------: | --------: | -----: |
| `aaññ` | 200 | 10 | 4 | 3000 | 0,5 | 2,254 | 0,001019 | 0,61 s |
| `alfabeto` | 200 | 50 | 88 | 2000 | 0,5 | 63,833 | 0,0279 | 54,0 s |
| `patentes` | 1080 | 40 | 36 | 2000 | 0,5 | 26,051 | 0,00901 | 70,1 s |
| `patentes_viejas` | 336 | 40 | 37 | 2000 | 0,5 | 26,412 | 0,0101 | 22,4 s |
| `mnist` | 784 | 30 | 10 | 60 | 0,1 | 435,897 | 6,812 | 29,5 s |

La Tabla 4.3 muestra en qué iteración el error bajó de tres valores. En `alfabeto`, el error se mantuvo entre 43,1 y 43,9 desde la iteración 2 hasta la 100 y recién bajó de 10 en la 217. Con menos iteraciones, la red no habría aprendido esa tipografía. En `mnist` el error no bajó de 1 en las 60 iteraciones.

Tabla 4.3. Primera iteración en que el error fue menor que cada valor.

| Tipografía | $L < 10$ | $L < 1$ | $L < 0{,}1$ |
| :--------- | -------: | ------: | ----------: |
| `aaññ` | 1 | 19 | 68 |
| `alfabeto` | 217 | 313 | 738 |
| `patentes` | 42 | 71 | 241 |
| `patentes_viejas` | 65 | 156 | 669 |
| `mnist` | 50 | no alcanzó | no alcanzó |

La Figura 4.1 muestra el error de cada iteración en escala logarítmica. El error de `aaññ`, `alfabeto`, `patentes` y `mnist` bajó en cada iteración. En `patentes_viejas` subió respecto de la iteración anterior en 91 iteraciones, entre la 409 y la 662, y después siguió bajando. Las curvas de `patentes` y `patentes_viejas` se superponen al comienzo del entrenamiento y terminan con errores parecidos (0,0090 y 0,0101).

<p align="center"><img src="Imagenes/4.2_Entrenamiento/curvas_error.png" alt="Error por iteración en el entrenamiento de las cinco tipografías, en escala logarítmica" width="720"></p>

Figura 4.1. Error $L$ por iteración. Cada punto final marca la última iteración. Fuente: registros de la carpeta `Resultados/`. El gráfico se genera con `Imagenes/4.2_Entrenamiento/graficar_curvas.py`.

### 4.3 Reconocimiento

Se ejecutó `procesar` sobre las imágenes con que se entrenó cada red y sobre imágenes de prueba. En las imágenes de prueba, el nombre del archivo es el texto esperado. Para saber qué mide cada prueba, se comparó cada celda de las imágenes de prueba con las celdas de la imagen de entrenamiento, píxel por píxel. La Tabla 4.4 muestra el resultado.

Tabla 4.4. Resultado del reconocimiento.

| Tipografía | Imagen | Caracteres | Acertados | Celdas idénticas a una del entrenamiento |
| :--------- | :----- | ---------: | --------: | ---------------------------------------: |
| `aaññ` | `aaññ.bmp` (entrenamiento) | 4 | 4 | 4 de 4 |
| `alfabeto` | `alfabeto.bmp` (entrenamiento) | 88 | 88 | 88 de 88 |
| `patentes` | `patentes.bmp` (entrenamiento) | 36 | 36 | 36 de 36 |
| `patentes_viejas` | `patentes_viejas.bmp` (entrenamiento) | 37 | 37 | 37 de 37 |
| `alfabeto` | `quijote.bmp` (8 renglones de 50) | 400 | 400 | 400 de 400 |
| `patentes` | 50 patentes completas | 400 | 400 (50 de 50 patentes) | 400 de 400 |
| `patentes_viejas` | 50 patentes completas | 350 | 350 (50 de 50 patentes) | 299 de 350 |
| `mnist` | `mnist.bmp` (entrenamiento) | 1000 | 995 (99,5 %) | 1000 de 1000 |
| `mnist` | 50 tiras de 5 dígitos | 250 | 214 (85,6 %) | 0 de 250 |

Las pruebas de `alfabeto` y de las patentes actuales usan celdas idénticas a las del entrenamiento. Por eso comprueban la lectura de la imagen completa y la separación de los caracteres, pero no la capacidad de la red para generalizar. En las patentes viejas, 51 de 350 celdas eran distintas de las del entrenamiento y se reconocieron todas. La única prueba con datos completamente nuevos fue la de `mnist`: ninguna de las 250 celdas coincidía con una de las 1000 del entrenamiento, y se acertó el 85,6 %. Sobre los 1000 dígitos con que se entrenó, la misma red acertó el 99,5 %. La diferencia de casi 14 puntos entre ambos valores indica sobreajuste.

El texto reconocido en `quijote.bmp` fue:

```
En un lugar de la Mancha, de cuyo nombre no quiero
acordarme, no ha mucho tiempo que vivía un hidalgo
de los de lanza en astillero, adarga antigua,
rocín flaco y galgo corredor. Una olla de algo más
vaca que carnero, salpicón las más noches, duelos
y quebrantos los sábados, lantejas los viernes,
algún palomino de añadidura los domingos,
consumían las tres partes de su hacienda.
```

### 4.4 Memoria

Se ejecutó Valgrind con `--leak-check=full`. La Tabla 4.5 muestra el resultado. Con `entrenar` se hicieron dos ejecuciones de 20 iteraciones sobre `aaññ`: una cargando la red ya guardada y otra creando una red nueva.

Tabla 4.5. Resultado de Valgrind.

| Programa | Caso | Asignaciones | Liberaciones | Errores |
| :------- | :--- | -----------: | -----------: | ------: |
| `procesar` | `alfabeto` sobre `quijote.bmp` | 4617 | 4617 | 0 |
| `entrenar` | `aaññ`, red cargada, 20 iteraciones | 1872 | 1872 | 0 |
| `entrenar` | `aaññ`, red nueva (3 capas, 10 neuronas), 20 iteraciones | 1875 | 1875 | 0 |

### 4.5 Defectos encontrados y corregidos

Durante los ensayos se encontraron defectos que se corrigieron. La Tabla 4.6 los resume. Las cifras del segundo y el cuarto defecto son de ensayos de desarrollo sin registro en la carpeta de resultados.

Tabla 4.6. Defectos encontrados durante los ensayos.

| Defecto | Síntoma | Corrección |
| :------ | :------ | :--------- |
| Las bibliotecas estaban copiadas en las dos carpetas y habían divergido (`relu`, `sigmoidea`) | Una red entrenada con una versión se evaluaba con otra | Se unificaron en `libs/` |
| Las derivadas de las activaciones recibían la entrada en lugar de la salida ya activada | Con sigmoidea, `alfabeto` y `patentes` no convergían: con 2000 iteraciones el error final quedó entre 42 y 55 en `alfabeto` (de 1 a 7 aciertos sobre 88) y entre 14 y 20 en `patentes` (de 8 a 10 sobre 36) | Las derivadas se calculan a partir de la salida, como en la ecuación 2.6 |
| El vector deseado y la decodificación usaban la cantidad de caracteres de la imagen y no la de clases | Con `mnist` (1000 caracteres y 10 clases) el error daba `nan` | Se usa la cantidad de clases y el 1 va en la neurona de la clase |
| La lectura de BMP calculaba `ancho / 8` bytes por fila | Con un ancho no múltiplo de 8 (`quijote.bmp`, 500 píxeles) se perdía el último byte de cada fila y se leía fuera de la memoria reservada. El último carácter de cada renglón salía mal | Se redondea hacia arriba: `(ancho + 7) / 8` |
| `procesar` no liberaba la matriz de píxeles de cada carácter | Valgrind informó 400 bloques perdidos en `quijote.bmp` | Se agregó `matriz_destruir` |
| `aaññ.txt` tenía fin de línea de Windows (`\r\n`) | En Linux, el `\r` superponía los caracteres en la terminal | Se ignora el `\r` al leer, y se convirtió el archivo |
| `procesar` no escribía saltos de línea | Todo el texto salía en una sola línea | Se escribe un salto al final de cada fila de caracteres |
| `retropropagar` modificaba los pesos de cada capa antes de usarlos para propagar el error a la capa anterior, y propagaba también el error de la neurona de sesgo | La prueba de gradiente numérico (4.7) falló en 12 de 15 casos. Con sigmoidea el error de las capas ocultas creció con $\eta$, y con ReLU e identidad fue grande aun con $\eta$ = 0,01 | Se propaga el error con los pesos sin modificar, la neurona de sesgo no recibe error y los pesos se actualizan al final. Se reentrenaron las cinco redes |

### 4.6 Estado de los requisitos

Tabla 4.7. Estado de cada requisito.

| Id | Estado | Evidencia |
| :-- | :----: | :-------- |
| RF1 | ✅ | Cinco configuraciones distintas (Tabla 4.2) |
| RF2 | ✅ | Error por iteración en los registros `*_entrenamiento.log` |
| RF3 | ✅ | Los `.bin` se leyeron en `procesar`. Valgrind cargó una red y la siguió entrenando (`valgrind_entrenar_red_cargada.log`) |
| RF4 | ✅ | Imágenes de 40 a 880 píxeles de ancho (Tabla 4.4) |
| RF5 | ⚠️ | Acierto total en las tipografías de letras y dígitos, aunque con celdas casi todas idénticas a las del entrenamiento. 85,6 % en `mnist`, con datos nuevos |
| RNF1 | ✅ | Compilación sin errores ni advertencias (4.1) |
| RNF2 | ✅ | Sin errores ni fugas en tres casos, incluida la creación de una red nueva (Tabla 4.5) |
| RNF3 | ⚠️ | La lectura de BMP arma los números byte a byte, pero solo se probó en procesadores x86-64 |

### 4.7 Verificación de la retropropagación

Para comprobar `retropropagar` se escribió una prueba de gradiente numérico, `Pruebas/gradiente.c`, que se ejecuta con `make test`. Para cada peso de la red, la prueba compara el gradiente que aplica `retropropagar` con la diferencia centrada del error, $(L(w + h) - L(w - h)) / 2h$, con $h$ = 0,01. Un peso se dio por correcto si la diferencia entre ambos gradientes no superaba $10^{-4}$ más el 1 % del mayor de los dos. La Tabla 4.8 informa el mayor cociente entre esa diferencia y la cota admitida en las capas ocultas: un valor menor que 1 es correcto. Se probaron cinco configuraciones con tres valores de $\eta$, antes y después de corregir el algoritmo. Los registros están en `prueba_gradiente_antes.log` y `prueba_gradiente_despues.log`.

Tabla 4.8. Mayor cociente entre el error y la cota admitida, en las capas ocultas.

| Configuración | Antes, $\eta$ = 1 | Antes, $\eta$ = 0,1 | Antes, $\eta$ = 0,01 | Después (los tres $\eta$) |
| :------------ | ---------------: | -----------------: | -------------------: | -----------------------: |
| 3 capas, sigmoidea | 12,48 | 1,29 | 0,16 | 0,03 |
| 4 capas, sigmoidea | 26,26 | 0,49 | 0,04 | 0,03 |
| 4 capas, tanh y sigmoidea | 68,13 | 1,06 | 1,33 | 0,03 |
| 3 capas, ReLU y sigmoidea | 90,16 | 89,86 | 94,59 | 0,03 |
| 3 capas, identidad | 110,32 | 99,25 | 99,38 | 0,05 |

La capa de salida coincidió con el gradiente numérico en todos los casos, antes y después (cociente de 0,02 como máximo). En las capas ocultas se vieron dos defectos. Con sigmoidea, el cociente creció con $\eta$ (0,16, 1,29 y 12,48 en la red de tres capas), porque `retropropagar` actualizaba los pesos de cada capa y después los usaba para propagar el error a la anterior: el gradiente de las capas ocultas se calculaba con pesos que ya habían cambiado en $\eta$ veces su gradiente. Con ReLU y con identidad el cociente fue de 90 a 110 aun con $\eta$ = 0,01, es decir que no dependía de $\eta$. La causa era que el error de la neurona de sesgo se propagaba a la capa anterior. Con sigmoidea y tanh ese error vale 0, porque la derivada se anula en el valor 1 de la neurona de sesgo, pero con ReLU e identidad no. La corrección propaga primero el error con los pesos sin modificar, deja sin error a la neurona de sesgo y actualiza todos los pesos al final. Con ella pasaron los 15 casos.

Las cinco redes entrenadas tienen una capa oculta con sigmoidea, de modo que solo las afectó el primer defecto. Se las reentrenó con las mismas configuraciones. Los textos reconocidos fueron idénticos a los anteriores, y la única diferencia en el reconocimiento fue la de `mnist` sobre los datos de entrenamiento, con 995 aciertos de 1000 en lugar de 994. La Tabla 4.9 compara el error final. Los registros previos a la corrección no se conservan en el repositorio.

Tabla 4.9. Error final antes y después de corregir `retropropagar`.

| Tipografía | $L$ final antes | $L$ final después |
| :--------- | --------------: | ----------------: |
| `aaññ` | 0,000938 | 0,001019 |
| `alfabeto` | 0,0595 | 0,0279 |
| `patentes` | 0,0159 | 0,00901 |
| `patentes_viejas` | 0,0166 | 0,0101 |
| `mnist` | 6,964 | 6,812 |

El error final fue menor en cuatro de las cinco tipografías y mayor en `aaññ`. Como cada configuración se entrenó una sola vez, no se midió la variación entre corridas (5.2) y no puede atribuirse la diferencia únicamente al algoritmo.

---

## 5. Conclusiones

### 5.1 Resultados obtenidos

Se construyó una red neuronal multicapa en C99, sin bibliotecas externas, y se la usó para reconocer texto en imágenes BMP monocromas. Se entrenaron cinco tipografías, con tiempos entre 0,6 s y 70 s. En las tipografías de letras y dígitos, la red reconoció todos los caracteres de las imágenes de prueba: 400 de 400 en un texto de ocho renglones y 750 de 750 en 100 patentes. Casi todas esas celdas eran idénticas a las del entrenamiento, así que esos resultados comprueban la lectura de imágenes completas y no la generalización. Con dígitos de MNIST, la red acertó 995 de 1000 dígitos de entrenamiento (99,5 %) y 214 de 250 dígitos nuevos (85,6 %).

Los ensayos también permitieron encontrar y corregir ocho defectos (Tabla 4.6). Los que más afectaron al entrenamiento fueron el cálculo de las derivadas, que impedía entrenar `alfabeto` y `patentes` con las configuraciones probadas, y el orden de actualización de los pesos en `retropropagar`, que detectó una prueba de gradiente numérico (4.7).

### 5.2 Limitaciones

- Solo se reconocen tipografías monoespaciadas, alineadas en una grilla, en imágenes BMP monocromas de 1 bit. No hay segmentación de caracteres.
- La generalización solo se midió con `mnist`, y fue del 85,6 %, frente al 99,5 % sobre los datos de entrenamiento. En ensayos de desarrollo, sin registro, subir las iteraciones de 60 a 200 bajó el error de entrenamiento de 6,81 a 1,04 y no mejoró el acierto con dígitos nuevos (214 y 213 de 250), lo que indica sobreajuste.
- Cada configuración se entrenó una sola vez. Los programas no inicializan la semilla aleatoria, de modo que el entrenamiento es reproducible pero no se pudo medir la variación entre corridas.
- El archivo `.bin` guarda `size_t` y `enum` con el tamaño de la plataforma, y puede no leerse en otra arquitectura.
- Si `entrenar` se interrumpe, deja el `.bin` vacío, porque lo abre para escribir antes de entrenar.
- Los mensajes de diagnóstico y el texto reconocido salen por la misma salida estándar.

### 5.3 Próximos pasos

- Armar un conjunto de prueba con ruido y deformaciones sobre las tipografías, para medir la generalización más allá de `mnist`.
- Agregar una semilla aleatoria configurable y repetir cada entrenamiento varias veces, para medir la variación.
- Mezclar el orden de los caracteres en cada iteración, con la semilla configurable, y agregar un término de momento a la actualización de los pesos. Compararlos con el entrenamiento actual con varias semillas, para saber si reducen las oscilaciones del error y las mesetas, como la de `alfabeto`. El momento obligaría a reducir $\eta$.
- Para `mnist`, probar más neuronas ocultas y parada temprana con un conjunto de validación separado, y reducir así la diferencia entre el 99,5 % y el 85,6 %.
- Guardar el `.bin` con tamaños fijos de entero, y la tipografía junto con la red.
- Enviar los mensajes de diagnóstico a la salida de errores.
- Ampliar las pruebas automáticas, hoy limitadas a la de gradiente de la retropropagación, a los demás TDA.
- Reconocer patentes recortadas y a color: leer BMP de 24 bits, pasarlos a gris y binarizarlos, segmentar los caracteres, validar el resultado con el formato de la patente y entrenar con ruido y deformaciones. Localizar la patente dentro de la foto de un auto queda fuera del alcance de esta biblioteca.

### 5.4 Otras aplicaciones posibles

La red no depende de las imágenes. Los TDA `redNeuronal_t` y `matriz_t` reciben y devuelven vectores de números, y la cantidad de capas, de neuronas y las funciones de activación se eligen libremente (Tablas 2.2 y 3.3). Lo que ata el proyecto a los caracteres son `imagen_t` y `tipografia_t`, y los programas `entrenar` y `procesar`. Para usar la red con otros datos, bastaría escribir un cargador que convierta cada ejemplo en un vector de entrada y, si se trata de una clasificación, en un vector deseado con un 1 en la neurona de su clase, como hace hoy `codificar_salida`.

Tabla 5.1. Aplicaciones posibles de la misma red con otros datos.

| Aplicación | Entrada | Salida | Activación de salida sugerida |
| :--------- | :------ | :----- | :---------------------------- |
| Funciones lógicas, como XOR | Varios valores (0 o 1) | 1 valor | Sigmoidea |
| Clasificación de una tabla de medidas, como el conjunto *Iris* [4], [5] | 4 medidas por flor | 3 neuronas, una por especie | Sigmoidea |
| Regresión, como estimar el precio de una vivienda a partir de sus características | Un vector de características | 1 valor continuo | Identidad |
| Predicción de una serie de tiempo corta | Los últimos N valores | El valor siguiente | Identidad |
| Imágenes pequeñas de tamaño fijo, como íconos o texturas | Los píxeles de la imagen | Una neurona por clase | Sigmoidea |

Cada uso funciona así:

- Funciones lógicas. Las entradas valen 0 o 1 y la salida es el valor de la función. XOR no puede resolverse sin una capa oculta, de modo que sirve como prueba mínima de que las capas intermedias aprenden. La misma red aprende AND, OR y otras funciones booleanas, con cualquier cantidad de entradas.
- Clasificación de una tabla de medidas. Cada ejemplo es una fila de medidas y la salida tiene una neurona por clase, con un 1 en la clase correcta, como hace hoy `codificar_salida`. El conjunto *Iris* [4], [5] reúne 150 flores de tres especies, con cuatro medidas de cada una, y es el ejemplo clásico de este tipo de problema.
- Regresión. La salida es un valor continuo y no una categoría, por ejemplo el precio estimado de una vivienda a partir de su superficie, sus ambientes y su antigüedad. Se usa una sola neurona de salida con activación de identidad, porque la sigmoidea no puede devolver valores fuera del intervalo de 0 a 1. El resultado se mide por la diferencia entre el valor estimado y el real, y no por un porcentaje de aciertos.
- Serie de tiempo corta. Se la convierte en una regresión con una ventana deslizante: la entrada son los últimos $N$ valores y la salida es el siguiente. Con una serie de $M$ valores se arman $M - N$ ejemplos, y los últimos se reservan para probar. Sirve para series con tendencias o ciclos claros, no para dependencias a largo plazo.
- Imágenes pequeñas de tamaño fijo. Los píxeles forman el vector de entrada y hay una neurona de salida por clase, como en `mnist`, con 784 entradas y 10 salidas. Todas las imágenes deben tener el mismo tamaño, y como la red no tiene convoluciones es sensible a los desplazamientos del objeto dentro de la imagen.

Para estos usos habría que resolver tres cosas que el reconocimiento de caracteres no exige. Primero, normalizar las entradas, por ejemplo al intervalo de 0 a 1: los píxeles de las tipografías ya valen 0 o 1, pero medidas sin escalar saturarían la sigmoidea y el entrenamiento no avanzaría. Segundo, separar un conjunto de prueba, porque los resultados de `mnist` mostraron que acertar sobre los datos de entrenamiento no mide la generalización (4.3). Tercero, tener en cuenta que se trata de un perceptrón multicapa simple, sin convoluciones ni recurrencia, y de un programa de un solo hilo: `mnist` con 1000 ejemplos tardó 29 s, de modo que conjuntos de decenas de miles de ejemplos requerirían optimizar el entrenamiento.

Ninguna de estas aplicaciones se probó en este trabajo. Se las menciona como una consecuencia del diseño modular de la biblioteca y no como un resultado medido.

---

## 6. Uso de herramientas de IA

El diseño y la programación en C del código original, terminado el 05/12/2024, fueron trabajo propio, al igual que la ejecución de los entrenamientos y de las evaluaciones del capítulo 4. Las tipografías de prueba, es decir, los archivos `.txt` y `.bmp`, se prepararon con fuentes y programas de terceros. Su origen y sus condiciones se detallan en `Tipografias/README.md`, y los programas no se incluyen en el repositorio.

Con posterioridad se usó un asistente de IA, Claude Code, en tres tareas: documentación, pruebas y depuración. La Tabla 6.1 las resume.

Tabla 6.1. Uso de herramientas de IA.

| Tarea | Uso | Intervención propia |
| :---- | :-- | :------------------ |
| Documentación | Lectura del código y redacción del esqueleto del informe, del README, del `.gitignore` y de la licencia | Revisión y corrección de los textos |
| Pruebas | Preparación de los comandos de ensayo y de la prueba de gradiente numérico (sección 4.7), y análisis de los resultados | Ejecución de los entrenamientos y de las evaluaciones en el equipo propio, y revisión de los registros de `Resultados/` |
| Depuración | Localización y propuesta de corrección de los defectos del código de la Tabla 4.6 | Revisión del código de las correcciones línea por línea, aprobación de cada cambio antes de publicarlo y reentrenamiento de las redes |

---

## 7. Bibliografía

[1] D. E. Rumelhart, G. E. Hinton y R. J. Williams, "Learning representations by back-propagating errors," *Nature*, vol. 323, pp. 533–536, 1986. [En línea]. Disponible en: https://doi.org/10.1038/323533a0

[2] X. Glorot y Y. Bengio, "Understanding the difficulty of training deep feedforward neural networks," en *Proc. 13th Int. Conf. Artificial Intelligence and Statistics (AISTATS)*, PMLR vol. 9, pp. 249–256, 2010. [En línea]. Disponible en: https://proceedings.mlr.press/v9/glorot10a.html

[3] Microsoft, "BITMAPFILEHEADER structure." [En línea]. Disponible en: https://learn.microsoft.com/en-us/windows/win32/api/wingdi/ns-wingdi-bitmapfileheader

[4] scikit-learn, "iris," *Hugging Face Datasets*. [En línea]. Disponible en: https://huggingface.co/datasets/scikit-learn/iris

[5] UCI Machine Learning, "Iris Species," *Kaggle*. [En línea]. Disponible en: https://www.kaggle.com/datasets/uciml/iris

[6] Y. LeCun, C. Cortes y C. J. C. Burges, "MNIST handwritten digit database," AT&T Labs, 2010. [En línea]. Disponible en: http://yann.lecun.com/exdb/mnist

[7] golbin, "TensorFlow-MNIST," *GitHub*, carpeta `mnist/data`, de donde se obtuvieron los archivos de MNIST usados. [En línea]. Disponible en: https://github.com/golbin/TensorFlow-MNIST/tree/master/mnist/data
