/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (C) 2026 The authors of the HLS project
 */

/* What the library may ask for and the host cannot do. */

#include <sys/stat.h>
#include <sys/time.h>
#include <sys/times.h>
#include <sys/types.h>
#include "host.h"

#define NONE(type, name, parameters) \
    type name parameters             \
    {                                \
        errno = ENOSYS;              \
        return (type)-1;             \
    }

#pragma GCC diagnostic ignored "-Wunused-parameter"

NONE(int, _link, (const char *from, const char *to))
NONE(int, _kill, (pid_t process, int signal))
NONE(pid_t, _fork, (void))
NONE(pid_t, _wait, (int *status))
NONE(int, _execve, (const char *name, char *const *arguments, char *const *environment))
NONE(clock_t, _times, (struct tms * times))
NONE(int, _gettimeofday, (struct timeval * time, void *zone))
NONE(int, _getentropy, (void *data, size_t size))

pid_t
_getpid(void)
{
    return 1;
}
