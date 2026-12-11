#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#ifndef STRING_H
#define STRING_H

typedef struct {
    char* str;
    uint64_t length;
    uint64_t capacity;
} String;

static inline String string_new(const char* c_str) {
    const uint64_t n = strlen(c_str);

    if (n == 0) return (String){0};

    String string;
    string.str    = (char*)malloc(n);
    string.length = n;
    
    memcpy(string.str, c_str, n);

    return string;
}

static inline void string_free(String* string) {
    if (!string) return;
    if (!string->str) return;
    free(string->str);
    *string = (String){0};
}

#endif // STRING_H