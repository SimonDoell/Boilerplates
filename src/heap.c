#include "heap.h"

#define PAGE_SIZE 4096LU
#define ALIGNMENT ((int)(sizeof(void*)))

struct page_t {
    void* allocation;
    struct page_t* next;
    uint64_t pos;
};

struct block_t {
    struct page_t* page;
    uint64_t pos;
};

typedef struct page_t  Page;
typedef struct block_t Block;

static Page page_head = {0};

void* heap_alloc(uint64_t size) {
    if (size > PAGE_SIZE) {
        printf("Asked allocation (%lu > %lu) too large!\n", size, PAGE_SIZE);
        printf("Alignment: %i\n", ALIGNMENT);
        return NULL;
    }

    if (!page_head.allocation) {
        page_head.allocation = mmap(NULL, PAGE_SIZE, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    }
    
    return NULL;
}

void heap_free(void* ptr) {
    if (!ptr) return;
}