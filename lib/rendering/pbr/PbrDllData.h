// Copyright 2026 theo-s | Gramoria
// SPDX-License-Identifier: Apache-2.0
// Windows DLL data import for moonray's rendering_pbr library (sample tables/partitions). Data used
// from another DLL must be declared dllimport outside the defining DLL; CMake defines
// rendering_pbr_EXPORTS while building it. Empty on every other platform.
#pragma once

#if defined(_WIN32) && !defined(rendering_pbr_EXPORTS)
#define MOONRAY_PBR_DATA_API __declspec(dllimport)
#else
#define MOONRAY_PBR_DATA_API
#endif
