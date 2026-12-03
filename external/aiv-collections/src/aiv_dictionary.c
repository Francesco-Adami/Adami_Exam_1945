#include <stdlib.h>
#include <string.h>

#include "aiv_dictionary.h"

// Bernstein classic hash
static size_t djb33x_hash(void *key, size_t keylen)
{
    register int hash = 5381;
    int i;
    unsigned char *key_as_num = (unsigned char *)key;
    for (i = 0; i < keylen; i++)
    {
        hash = ((hash << 5) + hash) ^ key_as_num[i];
    }
    return hash;
}

void aiv_dictionary_init(aiv_dictionary_t *dict)
{
    dict->hashmap_size = 1;
    dict->hashmap = calloc(dict->hashmap_size, sizeof(void *));
}

void aiv_dictionary_put(aiv_dictionary_t *dict, void *key, size_t key_size, void *data)
{
    size_t hash = djb33x_hash(key, key_size);
    size_t hash_index = hash % dict->hashmap_size;

    // scenario 1: Hash(key) not present
    if (!dict->hashmap[hash_index])
    {
        aiv_dictionary_node_t *node = malloc(sizeof(aiv_dictionary_node_t));
        node->value = data;
        node->key = key;
        node->key_size = key_size;
        node->next = NULL;

        dict->hashmap[hash_index] = node;
    }
    else // scenario 2: Hash(key) present
    {
        aiv_dictionary_node_t *node = dict->hashmap[hash_index];
        aiv_dictionary_node_t *last = NULL;

        // key already exist (update value)
        while (node)
        {
            last = node;

            if (key_size == node->key_size && !memcmp(node->key, key, key_size)) // siccome ritorna 0 se sono uguali metto il !
            {
                node->value = data;
                return;
            }

            node = node->next;
        }

        // key not exist (to be added)
        aiv_dictionary_node_t *new_node = malloc(sizeof(aiv_dictionary_node_t));
        new_node->value = data;
        new_node->key = key;
        new_node->key_size = key_size;
        new_node->next = NULL;

        last->next = new_node;
    }
}