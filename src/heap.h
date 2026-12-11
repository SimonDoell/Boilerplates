#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>

#ifndef HEAP_H
#define HEAP_H

void *heap_alloc(uint64_t size);
void heap_free(void *ptr);

#endif