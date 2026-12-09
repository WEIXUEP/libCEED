// Copyright (c) 2017-2026, Lawrence Livermore National Security, LLC and other CEED contributors.
// All Rights Reserved. See the top-level LICENSE and NOTICE files for details.
//
// SPDX-License-Identifier: BSD-2-Clause
//
// This file is part of CEED:  http://github.com/ceed

// This header does not have guards because it is included multiple times.

// List each backend registration function once here.
// This will be expanded inside CeedRegisterAll() to call each registration function in the order listed, and also to define weak symbol aliases for
// backends that are not configured.

// Always compiled
#include "ceed-backend-list-ref.h"
// CPU JiT, always compiled
#if !defined(_MSC_VER) || defined(CEED_BUILD_CPU_GEN)
#include "ceed-backend-list-cpu-gen.h"
#endif
// Requires AVX support
#if !defined(_MSC_VER) || defined(CEED_BUILD_AVX)
#include "ceed-backend-list-avx.h"
#endif
// Requires ARM SVE support
#if !defined(_MSC_VER) || defined(CEED_BUILD_SVE)
#include "ceed-backend-list-sve.h"
#endif
// Requires ARM SME support
#if !defined(_MSC_VER) || defined(CEED_BUILD_SME)
#include "ceed-backend-list-sme.h"
#endif
// Requires Valgrind
#if !defined(_MSC_VER) || defined(CEED_BUILD_MEMCHECK)
#include "ceed-backend-list-memcheck.h"
#endif
// Requires LIBXSMM
#if !defined(_MSC_VER) || defined(CEED_BUILD_XSMM)
#include "ceed-backend-list-xsmm.h"
#endif
// Requires CUDA
#if !defined(_MSC_VER) || defined(CEED_BUILD_CUDA)
#include "ceed-backend-list-cuda.h"
#endif
// Requires ROCm
#ifndef _MSC_VER
#include "ceed-backend-list-hip.h"
#endif
// Requires SYCL
#ifndef _MSC_VER
#include "ceed-backend-list-sycl.h"
#endif
// Requires MAGMA + (CUDA or ROCm)
#if !defined(_MSC_VER) || defined(CEED_BUILD_MAGMA)
#include "ceed-backend-list-magma.h"
#endif
