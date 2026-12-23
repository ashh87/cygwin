/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (C) 2026 The authors of the HLS project
 */

#include <fenv.h>

int
fegetround(void)
{
    return FE_TONEAREST;
}
