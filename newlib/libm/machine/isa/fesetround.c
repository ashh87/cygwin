/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (C) 2026 The authors of the HLS project
 */

#include <fenv.h>

int
fesetround(int mode)
{
    return mode != FE_TONEAREST;
}
