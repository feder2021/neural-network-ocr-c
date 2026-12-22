#ifndef REDNEURONAL_H 
#define REDNEURONAL_H

#include "matriz.h"
#include <stdio.h>
//TDA
typedef struct redNeuronal redNeuronal_t;

//FUNCIONES 

//Devuelve la salida en una matriz_t de la red neuronal para una entrada. 
matriz_t *redNeuronal_evaluar(redNeuronal_t *redNeuronal, matriz_t *entrada);

float calcular_error_cuadratico(const matriz_t *salida_deseada, const matriz_t *salida_obtenida);

bool redNeuronal_guardar(redNeuronal_t *red, FILE *f);

redNeuronal_t* redNeuronal_cargar(FILE *f);

void retropropagar(redNeuronal_t *red, const matriz_t *salida_deseada, float eta);
//CONSTRUCTOR
redNeuronal_t* redNeuronal_construir(size_t numero_capas, size_t *neuronas,  float (**funcion)(float));

//DESTRUCTOR

void redNeuronal_destruir(redNeuronal_t *redNeuronal);

//FUNCIONES DE ACTIVACION

float sigmoidea(float x);

float relu(float x);

float identidad(float x);

float tanh_activacion(float x);

float sigmoidea_derivada(float x);

float relu_derivada(float x);

float identidad_derivada(float x);

float tanh_activacion_derivada(float x);

 #endif // redNeuronal.h