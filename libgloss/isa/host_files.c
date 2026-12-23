/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (C) 2026 The authors of the HLS project
 */

#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "host.h"

int
_open(const char *name, int flags, int mode)
{
    int host = flags & O_ACCMODE;

    if (flags & O_CREAT)
        host |= 0100;
    if (flags & O_EXCL)
        host |= 0200;
    if (flags & O_TRUNC)
        host |= 01000;
    if (flags & O_APPEND)
        host |= 02000;
    return (int)__host_call(HOST_openat, HOST_AT_FDCWD, HOST_POINTER(name), strlen(name) + 1, host,
                            flags & O_CREAT ? mode : 0);
}

int
_close(int file)
{
    return (int)__host_call(HOST_close, file, 0, 0, 0, 0);
}

_READ_WRITE_RETURN_TYPE
_read(int file, void *data, size_t size)
{
    return (_READ_WRITE_RETURN_TYPE)__host_call(HOST_read, file, HOST_POINTER(data), size, 0, 0);
}

_READ_WRITE_RETURN_TYPE
_write(int file, const void *data, size_t size)
{
    return (_READ_WRITE_RETURN_TYPE)__host_call(HOST_write, file, HOST_POINTER(data), size, 0, 0);
}

off_t
_lseek(int file, off_t offset, int from)
{
    return (off_t)__host_call(HOST_lseek, file, offset, from, 0, 0);
}

int
_unlink(const char *name)
{
    return (int)__host_call(HOST_unlinkat, HOST_AT_FDCWD, HOST_POINTER(name), strlen(name) + 1, 0,
                            0);
}

int
_isatty(int file)
{
    if (file >= 0 && file <= 2)
        return 1;
    errno = ENOTTY;
    return 0;
}

/* The host has no call for these: what can be told by the others. */
int
_fstat(int file, struct stat *st)
{
    memset(st, 0, sizeof *st);
    st->st_blksize = 1024;
    if (file >= 0 && file <= 2) {
        st->st_mode = S_IFCHR | 0600;
        return 0;
    }
    off_t at = _lseek(file, 0, SEEK_CUR);
    if (at < 0)
        return -1;
    st->st_mode = S_IFREG | 0600;
    st->st_size = _lseek(file, 0, SEEK_END);
    return _lseek(file, at, SEEK_SET) < 0 ? -1 : 0;
}

int
_stat(const char *name, struct stat *st)
{
    int file = _open(name, O_RDONLY, 0);

    if (file < 0)
        return -1;
    int result = _fstat(file, st);
    _close(file);
    return result;
}
