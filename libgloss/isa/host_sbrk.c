/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (C) 2026 The authors of the HLS project
 */

#include <stddef.h>
#include "host.h"

/* From the linker script, or the command line of the linker. */
extern char _end[], __heap_end[];

void *
_sbrk(ptrdiff_t more)
{
    static char *heap = _end;

    if (more > __heap_end - heap || more < _end - heap) {
        errno = ENOMEM;
        return (void *)-1;
    }
    heap += more;
    return heap - more;
}
