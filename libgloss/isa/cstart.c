/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (C) 2026 The authors of the HLS project
 */

#include <stdlib.h>
#include <string.h>

extern char __bss_start[], _end[];

/* A linker script that has no place for the thread-local variables of the first
   thread leaves this out. */
extern char __tls_base[] __attribute__((weak));

extern void __libc_init_array(void);
extern void __libc_fini_array(void);
extern int main(int, char **, char **);

void _cstart(void) __attribute__((noreturn));

void
_cstart(void)
{
    static char *none[1];

    memset(__bss_start, 0, _end - __bss_start);
#ifdef __isa_thread_pointer__
    if (__tls_base)
        __builtin_set_thread_pointer(__tls_base);
#endif
    atexit(__libc_fini_array);
    __libc_init_array();
    exit(main(0, none, none));
}
