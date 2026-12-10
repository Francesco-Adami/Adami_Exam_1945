#ifndef GAME_UTILS_H
#define GAME_UTILS_H

#include <stdbool.h>
#include <stddef.h>

#include "aiv_vector.h"
#include "game_types.h"

/// @brief Svuota logicamente il vettore azzerando il contatore elementi
/// @param vec Puntatore al vettore
void vec_clear(aiv_vector_t *vec);

/// @brief Rimuove un elemento sostituendolo con l'ultimo del vettore
/// @param vec Puntatore al vettore
/// @param index Indice dell'elemento da rimuovere
void vec_remove_swap(aiv_vector_t *vec, size_t index);

/// @brief Verifica se due rettangoli si sovrappongono (AABB)
/// @param a Primo rettangolo
/// @param b Secondo rettangolo
/// @return True se i rettangoli si intersecano
bool rect_overlaps(Rect a, Rect b);

/// @brief Limita un valore float nell'intervallo [min_val, max_val]
/// @param value Valore da limitare
/// @param min_val Limite inferiore
/// @param max_val Limite superiore
/// @return Valore limitato nell'intervallo
float clampf(float value, float min_val, float max_val);

/// @brief Genera il prossimo numero pseudo-casuale con Xorshift32
/// @param state Puntatore allo stato del generatore
/// @return Valore pseudo-casuale a 32 bit
unsigned int rng_next(unsigned int *state);

/// @brief Genera un intero casuale nell'intervallo [min_val, max_val]
/// @param state Puntatore allo stato del generatore
/// @param min_val Valore minimo incluso
/// @param max_val Valore massimo incluso
/// @return Intero pseudo-casuale nell'intervallo
int rng_range_int(unsigned int *state, int min_val, int max_val);

/// @brief Genera un float casuale nell'intervallo [min_val, max_val]
/// @param state Puntatore allo stato del generatore
/// @param min_val Valore minimo
/// @param max_val Valore massimo
/// @return Float pseudo-casuale nell'intervallo
float rng_range_float(unsigned int *state, float min_val, float max_val);

#endif // GAME_UTILS_H
