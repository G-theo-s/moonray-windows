// Copyright 2026 theo-s | Gramoria
// SPDX-License-Identifier: Apache-2.0
// Windows DLL data import for moonray's rendering_shading library (AttributeKey tables, the
// StandardAttributes keys...). Static DATA members used from another DLL must be declared dllimport
// outside the defining DLL; CMake defines rendering_shading_EXPORTS while building it.
// Empty on every other platform. (Same pattern as scene_rdl2's rdl2/DllData.h.)
#pragma once

#if defined(_WIN32) && !defined(rendering_shading_EXPORTS)
#define MOONRAY_SHADING_DATA_API __declspec(dllimport)
#else
#define MOONRAY_SHADING_DATA_API
#endif
