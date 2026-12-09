// Copyright (c) 2026, Lawrence Livermore National Security, LLC and other CEED contributors.
// SPDX-License-Identifier: BSD-2-Clause
#include <ceed.h>
#include <ceed/backend.h>
#include <ceed/jit-tools.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char **argv) {
  const auto base = std::filesystem::absolute(argv[1]);
  std::filesystem::create_directories(base / "second" / "nested");
  std::ofstream(base / "second" / "nested" / "probe.h") << "// runtime source\n";
  std::string first = (base / "missing").string(), second = (base / "second").string();
#ifdef _WIN32
  const auto value = first + ";" + second;
  _putenv_s(argv[2], value.c_str());
#else
  const auto value = first + ":" + second;
  setenv(argv[2], value.c_str(), 1);
#endif
  Ceed ceed;
  CeedCall(CeedInit("/cpu/self/ref/serial", &ceed));
  if (argc > 3) {
    CeedCall(CeedSetErrorHandler(ceed, CeedErrorExit));
    const char *path = nullptr;
    return CeedGetJitAbsolutePath(ceed, "does-not-exist.h", &path);
  }
  CeedCall(CeedSetErrorHandler(ceed, CeedErrorStore));
  const char **roots;
  CeedInt count;
  CeedCall(CeedGetJitSourceRoots(ceed, &count, &roots));
  bool found_first = false, found_second = false;
  for (CeedInt i = 0; i < count; ++i) {
    found_first |= std::string(roots[i]) == (base / "missing").generic_string() + "/";
    found_second |= std::string(roots[i]) == (base / "second").generic_string() + "/";
  }
  CeedCall(CeedRestoreJitSourceRoots(ceed, &roots));
#if defined(CEED_EMBEDDED_JIT) || defined(CEED_DISABLE_JIT_SOURCE)
  if (found_first || found_second) return 1;
#else
  if (!found_first || !found_second) return 2;
  const char *path = nullptr;
  CeedCall(CeedGetJitAbsolutePath(ceed, "nested\\probe.h", &path));
  if (std::string(path) != (base / "second" / "nested" / "probe.h").generic_string()) return 3;
  CeedCall(CeedFree(&path));
  if (!CeedGetJitAbsolutePath(ceed, "does-not-exist.h", &path)) return 4;
  const char *message;
  CeedCall(CeedGetErrorMessage(ceed, &message));
  for (const auto &root : {base / "missing", base / "second"}) {
    if (std::string(message).find((root / "does-not-exist.h").generic_string()) == std::string::npos) return 5;
  }
  // Failed lookup must restore the root reader before applications can add roots.
  CeedCall(CeedAddJitSourceRoot(ceed, "extra/"));
#endif
  CeedCall(CeedDestroy(&ceed));
  return 0;
}
