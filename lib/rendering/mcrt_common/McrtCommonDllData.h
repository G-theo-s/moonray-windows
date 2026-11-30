// Copyright 2026 theo-s | Gramoria
// SPDX-License-Identifier: Apache-2.0
// Windows DLL data import for moonray's rendering_mcrt_common library (profile accumulator globals).
// Data used from another DLL must be declared dllimport outside the defining DLL; CMake defines
// rendering_mcrt_common_EXPORTS while building it. Empty on every other platform.
#pragma once

#if defined(_WIN32) && !defined(rendering_mcrt_common_EXPORTS)
#define MOONRAY_MCRT_COMMON_DATA_API __declspec(dllimport)
#else
#define MOONRAY_MCRT_COMMON_DATA_API
#endif
