/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (C) 2026 The authors of the HLS project
 */

#ifndef _SYS_FENV_H_
#define _SYS_FENV_H_

/* Floating point in software: it rounds to nearest, and keeps no exceptions. */
#define FE_ALL_EXCEPT 0
#define FE_TONEAREST  0

typedef int fenv_t;
typedef int fexcept_t;

extern const fenv_t *_fe_dfl_env;
#define FE_DFL_ENV _fe_dfl_env

#endif /* _SYS_FENV_H_ */
