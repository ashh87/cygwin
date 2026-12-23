/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (C) 2026 The authors of the HLS project
 */

#ifndef _ISA_HOST_H_
#define _ISA_HOST_H_

#include <stdint.h>

/* The numbers of Linux for new architectures. */
#define HOST_unlinkat 35
#define HOST_openat   56
#define HOST_close    57
#define HOST_lseek    62
#define HOST_read     63
#define HOST_write    64

#define HOST_AT_FDCWD (-100)

/* Returns -1 and sets errno if the host could not do it. */
int64_t __host_call(int number, int64_t a, int64_t b, int64_t c, int64_t d, int64_t e);

void    __host_tell(uint32_t value);

#define HOST_POINTER(p) ((int64_t)(uintptr_t)(p))

/* These functions set this one; the callers in the library copy it to that of the
   thread. */
#include <errno.h>
#undef errno
extern int errno;

#endif /* _ISA_HOST_H_ */
