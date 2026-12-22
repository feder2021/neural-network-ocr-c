/*
 * Prueba de gradiente numerico de retropropagar.
 *
 * Para cada peso w de la red se compara:
 *   - el gradiente analitico: el que aplica retropropagar. Como actualiza w := w - eta * g,
 *     se recupera como g = (w_antes - w_despues) / eta.
 *   - el gradiente numerico: diferencia centrada del error cuadratico,
 *     g ~ (E(w + h) - E(w - h)) / (2h).
 * Si retropropagar calcula bien la derivada, ambos coinciden salvo el ruido de la aritmetica float.
 * Un peso pasa si |analitico - numerico| <= ATOL + RTOL * max(|analitico|, |numerico|).
 * Se informa, por matriz de pesos, el mayor cociente entre ese error y la cota admitida:
 * un valor menor que 1 es correcto y uno mayor que 1 indica un gradiente distinto del real.
 *
 * Se incluye redNeuronal.c en lugar de enlazarlo para poder leer y modificar los pesos,
 * que el TDA mantiene ocultos.
 *
 * Uso: ./gradiente   (termina con codigo 0 si todos los casos pasan, 1 si alguno falla)
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../libs/redNeuronal.c"

#define H 1e-2f             /* paso de la diferencia centrada */
#define ATOL 1e-4f          /* error absoluto admitido: ruido de la aritmetica float */
#define RTOL 1e-2f          /* error relativo admitido */
#define MAX_CAPAS 8

typedef struct {
    const char *nombre;
    size_t capas;
    size_t neuronas[MAX_CAPAS];             /* sin contar el sesgo */
    float (*funciones[MAX_CAPAS])(float);
} caso_t;

static matriz_t *crear_vector(const float *v, size_t n) {
    matriz_t *m = _matriz_crear(1, n);
    for (size_t j = 0; j < n; j++) {
        matriz_setter(m, 0, j, v[j]);
    }
    return m;
}

/* redNeuronal_evaluar extiende la entrada, de modo que se le da una copia nueva en cada llamada. */
static float perdida(redNeuronal_t *red, const float *x, size_t n, const float *d, size_t m) {
    matriz_t *entrada = crear_vector(x, n);
    matriz_t *deseada = crear_vector(d, m);
    matriz_t *salida = redNeuronal_evaluar(red, entrada);
    float e = calcular_error_cuadratico(deseada, salida);
    matriz_destruir(entrada);
    matriz_destruir(deseada);
    return e;
}

static int probar(const caso_t *caso, float eta) {
    const float x[] = {0.9f, 0.1f, 0.6f};
    const float d[] = {1.0f, 0.0f};
    size_t n = caso->neuronas[0];
    size_t m = caso->neuronas[caso->capas - 1];
    size_t nw = caso->capas - 1;

    redNeuronal_t *red = redNeuronal_construir(caso->capas, (size_t *)caso->neuronas,
                                               (float (**)(float))caso->funciones);
    if (red == NULL) {
        fprintf(stderr, "no se pudo construir la red\n");
        return 1;
    }

    /* Copia de los pesos originales. */
    float **w0 = malloc(nw * sizeof(float *));
    for (size_t l = 0; l < nw; l++) {
        size_t f = matriz_filas(red->pesos[l]), c = matriz_columnas(red->pesos[l]);
        w0[l] = malloc(f * c * sizeof(float));
        for (size_t i = 0; i < f; i++)
            for (size_t j = 0; j < c; j++)
                w0[l][i * c + j] = matriz_obtener(red->pesos[l], i, j);
    }
    float **gnum = malloc(nw * sizeof(float *));

    /* Gradiente numerico. */
    for (size_t l = 0; l < nw; l++) {
        size_t f = matriz_filas(red->pesos[l]), c = matriz_columnas(red->pesos[l]);
        gnum[l] = malloc(f * c * sizeof(float));
        for (size_t i = 0; i < f; i++) {
            for (size_t j = 0; j < c; j++) {
                float w = w0[l][i * c + j];
                matriz_setter(red->pesos[l], i, j, w + H);
                float e_mas = perdida(red, x, n, d, m);
                matriz_setter(red->pesos[l], i, j, w - H);
                float e_menos = perdida(red, x, n, d, m);
                matriz_setter(red->pesos[l], i, j, w);
                gnum[l][i * c + j] = (e_mas - e_menos) / (2.0f * H);
            }
        }
    }

    /* Gradiente analitico: una pasada hacia adelante con los pesos originales y una retropropagacion. */
    perdida(red, x, n, d, m);
    matriz_t *deseada = crear_vector(d, m);
    retropropagar(red, deseada, eta);
    matriz_destruir(deseada);

    int fallo = 0;
    printf("%-34s eta = %-5g", caso->nombre, eta);
    for (size_t l = 0; l < nw; l++) {
        size_t f = matriz_filas(red->pesos[l]), c = matriz_columnas(red->pesos[l]);
        float peor = 0.0f;
        for (size_t i = 0; i < f; i++) {
            for (size_t j = 0; j < c; j++) {
                float ga = (w0[l][i * c + j] - matriz_obtener(red->pesos[l], i, j)) / eta;
                float gn = gnum[l][i * c + j];
                float escala = fmaxf(fabsf(ga), fabsf(gn));
                float err = fabsf(ga - gn) / (ATOL + RTOL * escala);
                if (err > peor) peor = err;
            }
        }
        printf("  W%zu: %8.2f", l, peor);
        if (peor > 1.0f) fallo = 1;
    }
    printf("  %s\n", fallo ? "FALLA" : "ok");

    for (size_t l = 0; l < nw; l++) { free(w0[l]); free(gnum[l]); }
    free(w0); free(gnum);
    redNeuronal_destruir(red);
    return fallo;
}

int main(void) {
    const caso_t casos[] = {
        {"3 capas, sigmoidea",            3, {3, 4, 2},       {sigmoidea, sigmoidea}},
        {"4 capas, sigmoidea",            4, {3, 5, 4, 2},    {sigmoidea, sigmoidea, sigmoidea}},
        {"4 capas, tanh y sigmoidea",     4, {3, 5, 4, 2},    {tanh_activacion, tanh_activacion, sigmoidea}},
        {"3 capas, ReLU y sigmoidea",     3, {3, 4, 2},       {relu, sigmoidea}},
        {"3 capas, identidad (regresion)",3, {3, 4, 2},       {identidad, identidad}},
    };
    const float etas[] = {1.0f, 0.1f, 0.01f};
    int fallos = 0;
    size_t total = 0;

    printf("Mayor cociente error / cota admitida, por matriz de pesos (correcto si es menor que 1)\n\n");
    for (size_t k = 0; k < sizeof(casos) / sizeof(casos[0]); k++) {
        for (size_t e = 0; e < sizeof(etas) / sizeof(etas[0]); e++) {
            fallos += probar(&casos[k], etas[e]);
            total++;
        }
    }
    printf("\n%d de %zu casos fallan\n", fallos, total);
    return fallos ? 1 : 0;
}
