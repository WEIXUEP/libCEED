/// Copyright (c) 2017-2026, Lawrence Livermore National Security, LLC and other CEED contributors.
/// All Rights Reserved. See the top-level LICENSE and NOTICE files for details.
///
/// SPDX-License-Identifier: BSD-2-Clause
///
/// This file is part of CEED:  http://github.com/ceed

/// @file
/// Public header for JiT utility components of libCEED
#pragma once

#include <ceed.h>

CEED_EXTERN int CeedCheckFilePath(Ceed ceed, const char *source_file_path, bool *is_valid);
CEED_EXTERN int CeedGetJitRelativePath(const char *absolute_file_path, const char **relative_file_path);
CEED_EXTERN int CeedGetJitAbsolutePath(Ceed ceed, const char *relative_file_path, const char **absolute_file_path);

/**
  @brief Runtime JiT source root override

  `CEED_JIT_SOURCE_ROOT` and compatibility alias `FEM_JIT_SOURCE_DIR` append
  roots after compiled-in paths. Use `;` on Windows and `:` on Unix. Embedded
  or CPU-protected builds ignore both variables. Missing-source errors list
  complete candidates through the configured error handler, without debug mode.
**/
