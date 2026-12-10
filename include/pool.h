#ifndef POOL_H
#define POOL_H

#include <stdbool.h>
#include <stddef.h>

#include "aiv_vector.h"

/// @brief Alloca un pool a capacità fissa basato su aiv_vector_t
/// @param pool Puntatore al vettore usato come pool
/// @param item_size Dimensione in byte di ciascun elemento
/// @param capacity Numero massimo di slot pre-allocati
/// @return True se l'allocazione è riuscita
bool pool_init(aiv_vector_t *pool, size_t item_size, size_t capacity);

/// @brief Disattiva tutti gli slot del pool senza riallocare memoria
/// @param pool Puntatore al pool da azzerare
void pool_reset(aiv_vector_t *pool);

/// @brief Libera la memoria allocata dal pool
/// @param pool Puntatore al pool da distruggere
void pool_destroy(aiv_vector_t *pool);

/// @brief Acquisisce il primo slot inattivo del pool e lo marca attivo
/// @param pool Puntatore al pool
/// @param active_offset Offset in byte del campo bool active
/// @return Puntatore allo slot acquisito o NULL se il pool è pieno
void *pool_acquire(aiv_vector_t *pool, size_t active_offset);

/// @brief Rilascia uno slot marcandolo inattivo per il riutilizzo
/// @param slot Puntatore allo slot da rilasciare
/// @param active_offset Offset in byte del campo bool active
void pool_release(void *slot, size_t active_offset);

/// @brief Conta quanti slot del pool sono attualmente attivi
/// @param pool Puntatore al pool
/// @param active_offset Offset in byte del campo bool active
/// @return Numero di elementi attivi nel pool
size_t pool_count_active(const aiv_vector_t *pool, size_t active_offset);

// Macro tipizzata per acquisire uno slot dal pool
#define POOL_ACQUIRE(pool_ptr, Type) \
    ((Type *)pool_acquire((pool_ptr), offsetof(Type, active)))

// Macro tipizzata per rilasciare uno slot nel pool
#define POOL_RELEASE(slot_ptr, Type) \
    pool_release((slot_ptr), offsetof(Type, active))

// Macro tipizzata per contare gli slot attivi nel pool
#define POOL_COUNT_ACTIVE(pool_ptr, Type) \
    pool_count_active((pool_ptr), offsetof(Type, active))

#endif // POOL_H
