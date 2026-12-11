#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifndef VEC_H
#define VEC_H

typedef struct {
  uint64_t length;
  uint64_t capacity;
} VecHeader;

#define vector(type) type *
#define VECTOR_HEADER(ptr) ((VecHeader *)(((char *)ptr) - sizeof(VecHeader)))
#define VECTOR_DATA_PTR(ptr) ((void *)(((char *)ptr) + sizeof(VecHeader)))

static inline void *vec_new(uint64_t type_size, uint64_t initial_count) {
  VecHeader *data =
      (VecHeader *)malloc(sizeof(VecHeader) + type_size * initial_count);
  data->length = initial_count;
  data->capacity = initial_count;
  return VECTOR_DATA_PTR(data);
}

static inline uint64_t vec_length(void *vector) {
  if (!vector)
    return 0;
  return VECTOR_HEADER(vector)->length;
}

static inline uint64_t vec_capacity(void *vector) {
  if (!vector)
    return 0;
  return VECTOR_HEADER(vector)->capacity;
}

static inline void vec_grow(void **vector, uint64_t grow_count,
                            uint64_t type_size) {
  if (!vector || !grow_count || !type_size)
    return;

  VecHeader *header = VECTOR_HEADER(*vector);

  header->length += grow_count;

  if (header->length > header->capacity) {
    uint64_t new_cap = header->capacity ? header->capacity * 2 : 1;
    header =
        (VecHeader *)realloc(header, sizeof(VecHeader) + new_cap * type_size);
    header->capacity = new_cap;
    *vector = VECTOR_DATA_PTR(header);
  }
}

#define VEC_GROW(vector_ptr, count)                                            \
  do {                                                                         \
    vec_grow((void **)(&(vector_ptr)), count, sizeof(*(vector_ptr)));          \
  } while (0)
#define VEC_PUSH(vector_ptr, value)                                            \
  do {                                                                         \
    vec_grow((void **)(&(vector_ptr)), 1, sizeof(*(vector_ptr)));              \
    (vector_ptr)[vec_length(vector_ptr) - 1] = (value);                        \
  } while (0)

static inline void vec_pop(void *vector) {
  if (!vector)
    return;

  VecHeader *header = VECTOR_HEADER(vector);

  if (header->length)
    header->length--;
}

static inline void vec_free(void *vector) {
  if (!vector)
    return;
  free(VECTOR_HEADER(vector));
}

#endif // VEC_H