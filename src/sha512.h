#include <stdbool.h>
#include "types.h"

#ifndef SHA512_H
#define SHA512_H

typedef union {
    u8  bytes[64];
    u64 words[8];
} Hash512;

static inline bool hash512_cmp(Hash512 a, Hash512 b) {
    for (u32 i = 0; i < 8; ++i)
        if (a.words[i] != b.words[i]) return false;
    return true;
}

static inline u64 ch_64(u64 x, u64 y, u64 z) {
    return (x & y) ^ (~x & z);
}

static inline u64 maj_64(u64 x, u64 y, u64 z) {
    return (x & y) ^ (x & z) ^ (y & z);
}

static inline u64 rotr_64(u64 x, u64 n) {
    return (x >> n) | (x << (64 - n));
}

static inline u64 rotl_64(u64 x, u64 n) {
    return (x << n) | (x >> (64 - n));
}

static inline u64 sigma0_64(u64 x) {
    return rotr_64(x, 28) ^ rotr_64(x, 34) ^ rotr_64(x, 39);
}

static inline u64 sigma1_64(u64 x) {
    return rotr_64(x, 14) ^ rotr_64(x, 18) ^ rotr_64(x, 41);
}

static inline u64 sigmoid0_64(u64 x) {
    return rotr_64(x, 1) ^ rotr_64(x, 8) ^ (x >> 7);
}

static inline u64 sigmoid1_64(u64 x) {
    return rotr_64(x, 19) ^ rotr_64(x, 61) ^ (x >> 6);
}

static inline Hash512 sha512(
    u8 const* bytes,
    u64 byte_count, /* should be u128 theoretically; practically u64 is enough */
    int* err /* optional pointer to a int that gives you the exit code of the function */
) {
    if (!bytes) {
        if (err) *err = 1;
        return (Hash512){.bytes = {0}};
    }

    // Constants
    static u64 K[80] = {
        0x428a2f98d728ae22, 0x7137449123ef65cd, 0xb5c0fbcfec4d3b2f, 0xe9b5dba58189dbbc,
        0x3956c25bf348b538, 0x59f111f1b605d019, 0x923f82a4af194f9b, 0xab1c5ed5da6d8118,
        0xd807aa98a3030242, 0x12835b0145706fbe, 0x243185be4ee4b28c, 0x550c7dc3d5ffb4e2,
        0x72be5d74f27b896f, 0x80deb1fe3b1696b1, 0x9bdc06a725c71235, 0xc19bf174cf692694,
        0xe49b69c19ef14ad2, 0xefbe4786384f25e3, 0x0fc19dc68b8cd5b5, 0x240ca1cc77ac9c65,
        0x2de92c6f592b0275, 0x4a7484aa6ea6e483, 0x5cb0a9dcbd41fbd4, 0x76f988da831153b5,
        0x983e5152ee66dfab, 0xa831c66d2db43210, 0xb00327c898fb213f, 0xbf597fc7beef0ee4,
        0xc6e00bf33da88fc2, 0xd5a79147930aa725, 0x06ca6351e003826f, 0x142929670a0e6e70,
        0x27b70a8546d22ffc, 0x2e1b21385c26c926, 0x4d2c6dfc5ac42aed, 0x53380d139d95b3df,
        0x650a73548baf63de, 0x766a0abb3c77b2a8, 0x81c2c92e47edaee6, 0x92722c851482353b,
        0xa2bfe8a14cf10364, 0xa81a664bbc423001, 0xc24b8b70d0f89791, 0xc76c51a30654be30,
        0xd192e819d6ef5218, 0xd69906245565a910, 0xf40e35855771202a, 0x106aa07032bbd1b8,
        0x19a4c116b8d2d0c8, 0x1e376c085141ab53, 0x2748774cdf8eeb99, 0x34b0bcb5e19b48a8,
        0x391c0cb3c5c95a63, 0x4ed8aa4ae3418acb, 0x5b9cca4f7763e373, 0x682e6ff3d6b2b8a3,
        0x748f82ee5defb2fc, 0x78a5636f43172f60, 0x84c87814a1f0ab72, 0x8cc702081a6439ec,
        0x90befffa23631e28, 0xa4506cebde82bde9, 0xbef9a3f7b2c67915, 0xc67178f2e372532b,
        0xca273eceea26619c, 0xd186b8c721c0c207, 0xeada7dd6cde0eb1e, 0xf57d4f7fee6ed178,
        0x06f067aa72176fba, 0x0a637dc5a2c898a6, 0x113f9804bef90dae, 0x1b710b35131c471b,
        0x28db77f523047d84, 0x32caab7b40c72493, 0x3c9ebe0a15c9bebc, 0x431d67c49c100d4c,
        0x4cc5d4becb3e42b6, 0x597f299cfc657e2a, 0x5fcb6fab3ad6faec, 0x6c44198c4a475817,
    };

    u64 padded_byte_count = ((byte_count + 1 /*zero bit/byte after the data*/ + 16 /*128-bit length in the back*/ + 127) / 128) * 128;
    u64 N = padded_byte_count / 128; // block count

    // Preprocessing: Padding the message
    u8 M[128 * N]; // N 1024 bit blocks: 1024 / 8 = 128 bytes
    
    for (u64 b = 0; b < padded_byte_count; ++b)
        if (b < byte_count)
            M[b] = bytes[b];
        else
            M[b] = 0;

    M[byte_count] = 0x80;
    
    u64 bit_count = byte_count * 8;
    
    for (u32 b = 0; b < 8; ++b) {
        M[padded_byte_count - b - 1] = (u8)(bit_count >> (b * 8));
    }
    
    for (u32 b = 0; b < 8; ++b) {
        M[padded_byte_count - b - 9] = 0;
    }

    u64 H[8] = {
        0x6a09e667f3bcc908,
        0xbb67ae8584caa73b,
        0x3c6ef372fe94f82b,
        0xa54ff53a5f1d36f1,
        0x510e527fade682d1,
        0x9b05688c2b3e6c1f,
        0x1f83d9abfb41bd6b,
        0x5be0cd19137e2179,
    };

    // Processing
    for (u64 i = 0; i < N; ++i) {
        u64 W[80]; // message schedule

        for (u64 t = 0; t < 80; ++t) {
            if (t < 16) {
                W[t] = 0;
                
                for (u32 j = 0; j < 8; ++j)
                    W[t] = (W[t] << 8) | M[i * 128 + t * 8 + j];
            } else {
                W[t] = sigmoid1_64(W[t-2]) + W[t-7] + sigmoid0_64(W[t-15]) + W[t-16];
            }
        }

        u64 a = H[0];
        u64 b = H[1];
        u64 c = H[2];
        u64 d = H[3];
        u64 e = H[4];
        u64 f = H[5];
        u64 g = H[6];
        u64 h = H[7];

        for (u64 t = 0; t < 80; ++t) {
            u64 T1 = h + sigma1_64(e) + ch_64(e, f, g) + K[t] + W[t];
            u64 T2 = sigma0_64(a) + maj_64(a, b, c);
            h = g;
            g = f;
            f = e;
            e = d + T1;
            d = c;
            c = b;
            b = a;
            a = T1 + T2;
        }

        H[0] = a + H[0];
        H[1] = b + H[1];
        H[2] = c + H[2];
        H[3] = d + H[3];
        H[4] = e + H[4];
        H[5] = f + H[5];
        H[6] = g + H[6];
        H[7] = h + H[7];
    }

    Hash512 hash;

    for (u64 b = 0; b < 64; ++b)
        hash.bytes[b] = (u8)(H[b / 8] >> (56 - (b % 8) * 8));

    if (err) *err = 0;

    return hash;
}

#endif // SHA512_H