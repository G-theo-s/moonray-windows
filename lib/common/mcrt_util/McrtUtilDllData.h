// Copyright 2026 theo-s | Gramoria
// SPDX-License-Identifier: Apache-2.0
// Windows DLL data import for moonray's common_mcrt_util library (CPUID statics). Data used from
// another DLL must be declared dllimport outside the defining DLL; CMake defines
// common_mcrt_util_EXPORTS while building it. Empty on every other platform.
#pragma once

#if defined(_WIN32) && !defined(common_mcrt_util_EXPORTS)
#define MOONRAY_MCRT_UTIL_DATA_API __declspec(dllimport)
#else
#define MOONRAY_MCRT_UTIL_DATA_API
#endif
