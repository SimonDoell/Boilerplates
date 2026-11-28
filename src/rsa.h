#include <stdbool.h>
#include "types.h"
#include "pcg32.h"

#ifndef RSA_H
#define RSA_H

typedef struct {
    u32 commen;
    u32 pub;
    u32 priv;
} rsa_keypair_t;

static inline bool is_prime(u32 n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;

    for (u32 i = 3; i <= n / i; ++i)
        if (n % i == 0) return false;

    return true;
}

static inline u32 random_prime(pcg32_random_t* rng) {
    for (;;) {
        u32 n = pcg32_random(rng) & 65535;
        
        if (is_prime(n))
            return n;
    }
}

static inline u32 gcd(u32 a, u32 b) {
    while (b != 0) {
        a %= b;
        
        if (a < b) {
            u32 tmp = a;
            a = b;
            b = tmp;
        }
    }

    return a;
}

static inline u32 gcd_extended(u32 a, u32 b, i64* x, i64* y) {
    if (b == 0) {
        *x = 1;
        *y = 0;
        return a;
    }
    
    i64 x1, y1;
    
    u32 gcd = gcd_extended(
        b, a % b, &x1, &y1
    );
    
    *x = y1;
    *y = x1 - (i64)(a / b) * y1;
    
    return gcd;
}

static inline rsa_keypair_t rsa_keygen(pcg32_random_t* rng) {
    u32 p = random_prime(rng);
    u32 q;
    do {q = random_prime(rng);} while (p == q);

    const u32 n   = p * q;
    const u32 phi = (p - 1) * (q - 1);

    u32 e;

    do {
        e = pcg32_random(rng) & 65535;
    } while (gcd(e, phi) != 1 || e >= phi || e <= 1);

    i64 x, y;
    gcd_extended(e, phi, &x, &y);

    x %= phi;
    if (x < 0)
        x += phi;

    u32 d = (u32)x;

    return (rsa_keypair_t){
        .commen = n,
        .pub    = e,
        .priv   = d,
    };
}

static inline u64 mod_pow(u64 base, u64 exp, u64 mod) {
    u64 res = 1;

    base %= mod;

    while (exp > 0) {
        if (exp & 1)
            res = (res * base) % mod;

        base = (base * base) % mod;
        exp >>= 1;
    }

    return res;
}

static inline u32 rsa_encrypt(rsa_keypair_t key, u32 n) {
    return (u32)mod_pow((u64)n, (u64)key.pub, (u64)key.commen);
}

static inline u32 rsa_decrypt(rsa_keypair_t key, u32 n) {
    return (u32)mod_pow((u64)n, (u64)key.priv, (u64)key.commen);
}

#endif