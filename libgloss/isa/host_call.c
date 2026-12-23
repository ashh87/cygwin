/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (C) 2026 The authors of the HLS project
 */

#include "host.h"

/* The host looks for these symbols. Each has 64 bits on every machine; the
   lower half counts when it is written. */
volatile uint32_t tohost[2] __attribute__((aligned(64)));
volatile uint32_t fromhost[2] __attribute__((aligned(64)));

void
__host_tell(uint32_t value)
{
    tohost[1] = 0;
    tohost[0] = value;
}

/* What the numbers of Linux and ours have in common needs no change. */
static int
host_errno(int err)
{
    switch (err) {
    case 35:
        return EDEADLK;
    case 36:
        return ENAMETOOLONG;
    case 37:
        return ENOLCK;
    case 38:
        return ENOSYS;
    case 39:
        return ENOTEMPTY;
    case 40:
        return ELOOP;
    case 75:
        return EOVERFLOW;
    default:
        return err < 35 ? err : EIO;
    }
}

int64_t
__host_call(int number, int64_t a, int64_t b, int64_t c, int64_t d, int64_t e)
{
    volatile int64_t call[8] __attribute__((aligned(64)));

    call[0] = number;
    call[1] = a;
    call[2] = b;
    call[3] = c;
    call[4] = d;
    call[5] = e;
    call[6] = 0;
    call[7] = 0;
    __asm__ volatile("" ::: "memory");
    __host_tell((uint32_t)(uintptr_t)call);
    while (!fromhost[0])
        ;
    fromhost[0] = 0;
    __asm__ volatile("" ::: "memory");

    int64_t result = call[0];
    if (result < 0) {
        errno = host_errno((int)-result);
        return -1;
    }
    return result;
}
