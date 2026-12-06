/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 joakimskurk */
/* 64-bit products without the FM-1's fault (DECISIONS "On a real FM-1"; felucca-bsp docs/CPU.md): at 360 MHz a
 * 32 x 32 -> 64-bit multiply inlined among loads now and then leaves a register one bit off (bit 23): a loop index,
 * sp, a sample. Found in an AAC decoder that crashed every few minutes; with each multiply in a function of its own
 * it ran clean. So a product that needs 64 bits is one of the functions here that load nothing (out of line), and
 * one whose factor is small enough is two 32-bit products instead (Felucca's split for LOFI's tone filter,
 * Felucca-Engines#4), as cheap as the 64-bit one was and with no call. Both give the bits the 64-bit product gave:
 * the host tests (MELLO_MUL_CHECK) check each 32-bit one against it, and tools/build.py checks the firmware (a
 * function with a 64-bit multiply has no loads). */
#ifndef MELLO_MUL64_H
#define MELLO_MUL64_H

#include <stdint.h>

#if defined(__GNUC__) || defined(__clang__)
#define MELLO_MUL64_FN static __attribute__((noinline, unused))
#else
#define MELLO_MUL64_FN static
#endif

/* ---- out of line, in registers only */
/* a x b, all 64 bits */
MELLO_MUL64_FN int64_t mul64(int32_t a, int32_t b)
{
    return (int64_t)a * b;
}
MELLO_MUL64_FN uint64_t mulu64(uint32_t a, uint32_t b)
{
    return (uint64_t)a * b;
}
/* acc + a x b */
MELLO_MUL64_FN int64_t mac64(int64_t acc, int32_t a, int32_t b)
{
    return acc + (int64_t)a * b;
}
/* (int32_t)((a x b) >> k): floored, the low 32 bits */
MELLO_MUL64_FN int32_t mul64_shr(int32_t a, int32_t b, uint32_t k)
{
    return (int32_t)(((int64_t)a * b) >> k);
}
MELLO_MUL64_FN uint32_t mulu64_shr(uint32_t a, uint32_t b, uint32_t k)
{
    return (uint32_t)(((uint64_t)a * b) >> k);
}
/* a x b / 2^k towards zero, as a divide, the low 32 bits (the product out of line, the rest here: it needs more
 * registers than a function that loads nothing has) */
static inline int32_t mul64_tz(int32_t a, int32_t b, uint32_t k)
{
    int64_t p = mul64(a, b);
    return (int32_t)(p >= 0 ? p >> k : -((-p) >> k));
}

/* ---- in 32 bits: a = (a >> k) 2^k + (a & (2^k - 1)), so a b / 2^k = (a >> k) b + (a & (2^k - 1)) b / 2^k exactly.
 * The second product is under 2^32 when b is under 2^(32 - k) (2^(31 - k) either way for a signed b); the first
 * wraps past 2^32 as the 64-bit product's low word does. Any a; k from 1 to 31. */
#ifdef MELLO_MUL_CHECK
#include <stdio.h>
#include <stdlib.h>
static void mul_checked(const char *f, int32_t a, int32_t b, uint32_t k, int32_t got, int32_t want,
                        int range_ok)
{
    if (got == want && range_ok) return;
    fprintf(stderr, "%s(%ld, %ld, %u) = %ld, the 64-bit product's %ld%s\n", f, (long)a, (long)b, (unsigned)k,
            (long)got, (long)want, range_ok ? "" : " (b out of range)");
    abort();
}
#define MUL32_CHECK(f, a, b, k, got, tz, range_ok)                                                           \
    do {                                                                                                     \
        int64_t p_ = (int64_t)(a) * (b);                                                                     \
        mul_checked(f, a, (int32_t)(b), k, got,                                                              \
                    (int32_t)((tz) ? (p_ >= 0 ? p_ >> (k) : -((-p_) >> (k))) : p_ >> (k)), range_ok);        \
    } while (0)
#else
#define MUL32_CHECK(f, a, b, k, got, tz, range_ok) ((void)0)
#endif
/* (int32_t)((a x b) >> k), floored, 0 <= b < 2^(32 - k) */
static inline int32_t mulu_fl(int32_t a, uint32_t b, uint32_t k)
{
    uint32_t m = (1u << k) - 1u, r = (uint32_t)(a >> k) * b + ((((uint32_t)a & m) * b) >> k);
    MUL32_CHECK("mulu_fl", a, (int64_t)b, k, (int32_t)r, 0, b <= (0xFFFFFFFFu >> k));
    return (int32_t)r;
}
/* a x b / 2^k towards zero, 0 <= b < 2^(32 - k) */
static inline int32_t mulu_tz(int32_t a, uint32_t b, uint32_t k)
{
    uint32_t m = (1u << k) - 1u,
             r = (uint32_t)(a >> k) * b + ((((uint32_t)a & m) * b + ((uint32_t)(a >> 31) & m)) >> k);
    MUL32_CHECK("mulu_tz", a, (int64_t)b, k, (int32_t)r, 1, b <= (0xFFFFFFFFu >> k));
    return (int32_t)r;
}
/* (int32_t)((a x b) >> k), floored, |b| < 2^(31 - k) */
static inline int32_t muls_fl(int32_t a, int32_t b, uint32_t k)
{
    int32_t m = (int32_t)((1u << k) - 1u);
    uint32_t r = (uint32_t)(a >> k) * (uint32_t)b + (uint32_t)(((a & m) * b) >> k);
    MUL32_CHECK("muls_fl", a, b, k, (int32_t)r, 0, b < (1 << (31u - k)) && b > -(1 << (31u - k)));
    return (int32_t)r;
}
/* a x b / 2^k towards zero, |b| < 2^(31 - k) */
static inline int32_t muls_tz(int32_t a, int32_t b, uint32_t k)
{
    int32_t m = (int32_t)((1u << k) - 1u);
    uint32_t r = (uint32_t)(a >> k) * (uint32_t)b + (uint32_t)(((a & m) * b + (((a ^ b) >> 31) & m)) >> k);
    MUL32_CHECK("muls_tz", a, b, k, (int32_t)r, 1, b < (1 << (31u - k)) && b > -(1 << (31u - k)));
    return (int32_t)r;
}
/* (int32_t)((a x b) >> k) for any a and b: in 32 bits when either factor is small, else out of line */
static inline int32_t mul_fl(int32_t a, int32_t b, uint32_t k)
{
    int32_t h = 1 << (31u - k);
    if (b < h && b > -h) return muls_fl(a, b, k);
    if (a < h && a > -h) return muls_fl(b, a, k);
    return mul64_shr(a, b, k);
}
/* a x b / 2^k towards zero for any a and b: in 32 bits when either factor is small, else out of line */
static inline int32_t mul_tz(int32_t a, int32_t b, uint32_t k)
{
    int32_t h = 1 << (31u - k);
    if (b < h && b > -h) return muls_tz(a, b, k);
    if (a < h && a > -h) return muls_tz(b, a, k);
    return mul64_tz(a, b, k);
}

#endif
