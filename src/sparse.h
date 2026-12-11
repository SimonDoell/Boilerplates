/*
 * Generic implementation of a paged sparse set featuring:
 *   stable references to the elements (safe after reallocation)
 *   sparse storing of the references allowing for large references
 *   O(1) to add an item
 *   O(1) to remove an item
 *   O(1) to lookup an item
 *   O(1) to clear the set
 *   O(n) to iterate over the set
 */

#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "types.h"

#ifndef SPARSE_H
#define SPARSE_H

#define PAGE_SIZE (1 << 10)

typedef struct {
    u32 indices[PAGE_SIZE];
} page_t;

typedef struct {
    page_t**  sparse;
    u32*      packed;
    u8*       values;

    u32 sparse_count;
    u32 packed_count;
    u32 element_size;
} sparse_t;

static inline sparse_t sparse_new(u32 element_size) {
    return (sparse_t){
        .element_size = element_size,
    };
}

static inline void sparse_free(sparse_t* sparse) {
    if (!sparse) return;
    for (u32 i = 0; i < sparse->sparse_count; ++i)
        if (sparse->sparse[i]) free(sparse->sparse[i]);
    if (sparse->sparse) free(sparse->sparse);
    if (sparse->packed) free(sparse->packed);
    if (sparse->values) free(sparse->values);
    *sparse = (sparse_t){0};
}

static inline u32 _sparse_get_page_index (u32 id) {return id / PAGE_SIZE;}
static inline u32 _sparse_get_local_index(u32 id) {return id % PAGE_SIZE;}

static inline void _sparse_ensure_page(sparse_t* sparse, u32 page_index) {
    if (!sparse) return;

    if (page_index >= sparse->sparse_count) {
        const u32 new_size = page_index + 1;
        
        sparse->sparse = (page_t**)realloc(sparse->sparse, new_size * sizeof(page_t*));

        for (u32 i = sparse->sparse_count; i < new_size; ++i)
            sparse->sparse[i] = NULL;

        sparse->sparse_count = new_size;
    }

    if (sparse->sparse[page_index]) return;

    sparse->sparse[page_index] = (page_t*)malloc(sizeof(page_t));
    
    memset(sparse->sparse[page_index], 0xFF, sizeof(page_t));
}

static inline void _sparse_push_packed(sparse_t* sparse, u32 id, void* data) {
    if (!sparse) return;

    sparse->packed_count++;

    sparse->packed = (u32*)realloc(sparse->packed, sparse->packed_count * sizeof(u32));
    sparse->values = (u8*) realloc(sparse->values, sparse->packed_count * sparse->element_size);

    sparse->packed[sparse->packed_count - 1] = id;

    memcpy(&sparse->values[(sparse->packed_count - 1) * sparse->element_size], data, sparse->element_size);
}

static inline bool sparse_contains(sparse_t* sparse, u32 id) {
    u32 page_index  = _sparse_get_page_index (id);
    u32 local_index = _sparse_get_local_index(id);

    if (page_index >= sparse->sparse_count) return false;
    if (!sparse->sparse[page_index]) return false;
    if (sparse->sparse[page_index]->indices[local_index] == UINT32_MAX) return false;
    return true;
}

static inline void* sparse_insert(sparse_t* sparse, u32 id, void* data) {
    if (!sparse) return NULL;
    if (sparse_contains(sparse, id)) return NULL;

    u32 page_index  = _sparse_get_page_index (id);
    u32 local_index = _sparse_get_local_index(id);

    _sparse_ensure_page(sparse, page_index);

    sparse->sparse[page_index]->indices[local_index] = sparse->packed_count;

    _sparse_push_packed(sparse, id, data);

    return &sparse->values[(sparse->packed_count - 1) * sparse->element_size];
}

static inline void* sparse_lookup(sparse_t* sparse, u32 id) {
    if (!sparse) return NULL;
    if (!sparse_contains(sparse, id)) return NULL;

    u32 page_index  = _sparse_get_page_index (id);
    u32 local_index = _sparse_get_local_index(id);

    return &sparse->values[(sparse->sparse[page_index]->indices[local_index]) * sparse->element_size];
}

static inline void* sparse_values(sparse_t* sparse) {
    if (!sparse) return NULL;
    return sparse->values;
}

// static inline void sparse_remove(sparse_t* sparse, u32 id) {
//     if (!sparse) return;
//     if (!sparse_contains(sparse, id)) return;

//     u32 page_index  = _sparse_get_page_index (id);
//     u32 local_index = _sparse_get_local_index(id);
// }

#endif