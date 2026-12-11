#ifndef ALIGNOF_H
#define ALIGNOF_H

#ifndef ALIGNOF
    #if defined(_MSC_VER)
        #define ALIGNOF(type) __alignof(type)
    #elif defined(__GNUC__) || defined(__clang__)
        #define ALIGNOF(type) __alignof__(type)
    #else
        #error "ALIGNOF is not supported by this compiler"
    #endif
#endif

#endif