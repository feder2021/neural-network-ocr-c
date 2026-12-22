# Multilayer neural network in C for character recognition (OCR)

*[Leer en español](README.es.md)*

[![CI](https://github.com/feder2021/neural-network-ocr-c/actions/workflows/ci.yml/badge.svg)](https://github.com/feder2021/neural-network-ocr-c/actions/workflows/ci.yml)

A multilayer neural network library written in C99 with no external dependencies, and two programs that use it: one trains the network on a typeface and the other reads the text in an image.

Theory, design and tests are in the technical report, which is written in Spanish: [Informe.md](Informe.md) (also as a [PDF](Informe.pdf)).

> The code uses Spanish names (`matriz_t`, `entrenar`, `procesar`, and so on). The table in [Project layout](#project-layout) gives the English equivalents.

## What it does

- Builds a network with any number of layers and neurons. Each layer uses an activation function of your choice: sigmoid, ReLU, identity or hyperbolic tangent.
- Trains it with backpropagation, using a monospaced typeface stored as a monochrome BMP.
- Saves and loads the network in a binary file, so training can be resumed.
- Recognizes the text in a monochrome BMP image, one character at a time.

## Project layout

```
libs/              Shared abstract data types: matrix, image, typeface and neural network
Tipografias/       One folder per typeface, with its .txt, its .bmp and the trained network (.bin)
Resultados/        Logs of the experiments (training, recognition, Valgrind and gradient test)
Pruebas/           Numerical gradient test of backpropagation (gradiente.c and Makefile)
Entrenamiento/     The entrenar (train) program: entrenar.c and Makefile
Procesamiento/     The procesar (process) program: procesar.c and Makefile
Imagenes/          Diagrams of the report
Informe.md         Technical report (in Spanish)
```

There are four abstract data types (ADTs):

| ADT | File | Role |
| :-- | :--- | :--- |
| `matriz_t` (matrix) | `libs/matriz.c` | Dynamic matrix of `float`: product, bias extension, element-wise function, binary read and write |
| `imagen_t` (image) | `libs/imagen.c` | Reads 1-bit monochrome BMP files and returns their pixels |
| `tipografia_t` (typeface) | `libs/tipografia.c` | Reads the typeface `.txt`, extracts each character from the image, and encodes or decodes the network output |
| `redNeuronal_t` (neural network) | `libs/redNeuronal.c` | Layers, weights and activations: evaluate, backpropagate, save and load |

## Requirements

- A C compiler with C99 support (GCC).
- `make`.
- Optional: Valgrind, to check for memory leaks.

## Build

Each program is built separately, with `-Wall -Werror -std=c99 -pedantic`:

```sh
cd Entrenamiento && make      # builds ./entrenar
cd ../Procesamiento && make   # builds ./procesar
```

`make clean` removes the object files and the executable in that folder.

With MinGW on Windows, older versions of `printf` do not recognize `%zu`, and `-Werror` stops the build. Add `-D__USE_MINGW_ANSI_STDIO=1` to `CFLAGS` to fix it.

## Typeface format

A typeface is three files with the same base name:

| File | Contents |
| :--- | :------- |
| `name.txt` | First line: number of characters, then width and height in pixels (`36 24 45`). Then one class number per character and, last, one line with the representation of each class |
| `name.bmp` | 1-bit monochrome BMP with all the characters in a single row, one after another |
| `name.bin` | Trained network. Created by `entrenar` |

The number of network inputs is width × height. The number of outputs is the number of representations in the `.txt`.

## Train

```sh
./entrenar <typeface> <iterations> <eta>
```

- `typeface`: path without extension, for example `../Tipografias/alfabeto/alfabeto`.
- `iterations`: number of complete passes over all the characters.
- `eta`: learning rate.

If `name.bin` does not exist, the program asks for the network configuration (the prompts are in Spanish):

```
Numero de capas: 5
Numero de neuronas para la capa I^1: 36
Numero de neuronas para la capa I^2: 35
Numero de neuronas para la capa I^3: 30
Activaciones: 0 -> Sigmoidea, 1 -> ReLU, 2 -> Identidad, 3 -> Tanh
Activación para la capa I^0 -> I^1: 0
...
```

The number of layers includes the input and the output, and must be at least 3. The input and output neurons are fixed by the typeface. There is one activation per step between layers, that is, one fewer than the number of layers.

The `.bin` is saved next to the `.txt` and the `.bmp`, in the typeface folder, and `procesar` reads it from there: there is nothing to copy.

If `name.bin` already exists, the network is loaded and training continues from that point. Each iteration prints the total squared error `L`. When it finishes, the network is saved to `name.bin`.

Example:

```sh
cd Entrenamiento
./entrenar ../Tipografias/patentes/patentes 20 0.001
```

## Process an image

```sh
./procesar <typeface> <image>
```

- `typeface`: path without extension of the already trained typeface (uses the `.txt` and the `.bin`).
- `image`: path of the BMP to read, without extension. The program appends `.bmp`.

The image must be a grid of characters the size of the typeface. The recognized text is written to standard output.

Example with the included samples:

```sh
cd Procesamiento
./procesar ../Tipografias/alfabeto/alfabeto ../Tipografias/alfabeto/quijote
```

## Tests

`Pruebas/gradiente.c` compares, for every weight of the network, the gradient computed by `retropropagar` (backpropagate) against a finite difference of the error. It covers networks of 3 and 4 layers with sigmoid, tanh, ReLU and identity, and exits with code 0 if all the cases agree:

```sh
cd Pruebas
make test
```

## Other uses

The library in `libs/` does not depend on images: the network receives and returns vectors of numbers (`matriz_t`), and the layers, neurons and activations are chosen freely. Only the `entrenar` and `procesar` programs are tied to characters. With other code that turns data into normalized vectors, the same network can classify rows of a table of measurements or, with an identity activation on the output, estimate a continuous value. These uses were not tested in this repository.

## Results

Experiments on Ubuntu 22.04 (WSL 2), GCC 11.4.0. One hidden layer, sigmoid, a single run per typeface:

| Typeface | Hidden neurons | Iterations | Time | Result |
| :------- | -------------: | ---------: | ---: | :----- |
| `aaññ` | 10 | 3000 | 0.6 s | 4 of 4 |
| `alfabeto` | 50 | 2000 | 54 s | 88 of 88, and 400 of 400 in an 8-line text |
| `patentes` | 40 | 2000 | 70 s | 50 of 50 license plates |
| `patentes_viejas` | 40 | 2000 | 22 s | 50 of 50 license plates |
| `mnist` | 30 | 60 | 30 s | 995 of 1000 training digits (99.5 %); 214 of 250 unseen digits (85.6 %) |

<p align="center"><img src="Imagenes/4.2_Entrenamiento/curvas_error_en.png" alt="Error per iteration when training the five typefaces" width="720"></p>

The test images for the letter typefaces use the same drawings as the training, so those results check that the image is read correctly, not that the network generalizes. Only `mnist` was measured on new data. Details, limitations and fixed defects are in chapters 4 and 5 of the [report](Informe.md) (in Spanish). The logs are in [Resultados/](Resultados/).

## License

The code is under the MIT license. See [LICENSE](LICENSE).

The sample typefaces in the `Tipografias/` folder (images and one font) are not covered by the MIT license. Each has its own origin and its own terms, described in [Tipografias/README.md](Tipografias/README.md) (in Spanish).

© 2026 Federico Romero.
