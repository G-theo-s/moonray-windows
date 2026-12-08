# Copyright 2023-2024 DreamWorks Animation LLC
# SPDX-License-Identifier: Apache-2.0

set(target moonray_rendering_pbr_tests)

# ----------------------------------------
# compile some ispc sources to object files
set(objLib ${target}_objlib)
add_library(${objLib} OBJECT)

target_sources(${objLib}
    PRIVATE
        BsdfFactory.ispc
        TestBsdf.ispc
        TestBsdfOneSampler.ispc
        TestBssrdf.ispc
        TestDistribution.ispc
        TestLightSetSampler.ispc
        TestLights.ispc
        TestLightUtil.ispc
        TestSampler.ispc
        TestUtil.ispc
)

file(RELATIVE_PATH relBinDir ${CMAKE_BINARY_DIR} ${CMAKE_CURRENT_BINARY_DIR})
set_target_properties(${objLib} PROPERTIES
    ISPC_HEADER_SUFFIX _ispc_stubs.h
    ISPC_HEADER_DIRECTORY ${OMR_ISPC_HEADER_ROOT}/${relBinDir}
    ISPC_INSTRUCTION_SETS ${GLOBAL_ISPC_INSTRUCTION_SETS}
    LINKER_LANGUAGE CXX
)

target_link_libraries(${objLib}
    PRIVATE
        Moonray::rendering_shading
        Moonray::rendering_pbr)

# Set standard compile/link options
Moonray_ispc_compile_options(${objLib})
Moonray_link_options(${objLib})

get_target_property(objLibDeps ${objLib} ISPC_DEP_TARGET)
if(objLibDeps)
    add_dependencies(${objLibDeps} 
        Moonray::rendering_shading
        Moonray::rendering_pbr
    )
endif()

# ----------------------------------------

add_executable(${target})

get_target_property(ISPC_TARGET_OBJECTS ${objLib} TARGET_OBJECTS)
target_sources(${target}
    PRIVATE
        main.cc
        TestBsdfCommon.cc
        TestBsdfCommonTaskOneSampler.cc
        TestBsdfCommonTaskSampler.cc
        TestBsdfOneSampler.cc
        TestBsdfOneSamplerv.cc
        TestBsdfSampler.cc
        TestBsdfv.cc
        TestBsdfvTask.cc
        TestBssrdf.cc
        TestDistribution.cc
        TestLights.cc
        TestLightSetSampler.cc
        TestLightTree.cc
        TestLightUtil.cc
        TestSampler.cc
        TestSceneContext.cc
        # pull in our ispc object files
        ${ISPC_TARGET_OBJECTS}
)

# The tests read sampler tables that rendering_pbr defines as plain extern data, from ISPC code and
# from inline functions. ISPC cannot import data from a DLL, and these declarations do not import it,
# so on Windows the tests define their own copy of those tables.
if (WIN32)
    target_sources(${target}
        PRIVATE
            ${PROJECT_SOURCE_DIR}/lib/rendering/pbr/sampler/Moebius.cc
            ${PROJECT_SOURCE_DIR}/lib/rendering/pbr/sampler/PixelScramble.cc
    )
endif()

target_include_directories(${target}
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
)

if (NOT IsDarwinPlatform)
    set(PlatformSpecificLibs atomic)
endif()

target_link_libraries(${target}
    PRIVATE
        Moonray::common_mcrt_macros
        Moonray::common_mcrt_util
        Moonray::common_time
        Moonray::rendering_geom
        Moonray::rendering_mcrt_common
        Moonray::rendering_pbr
        Moonray::rendering_rndr
        Moonray::rendering_shading
        SceneRdl2::common_except
        SceneRdl2::common_fb_util
        SceneRdl2::common_math
        SceneRdl2::pdevunit
        SceneRdl2::render_util
        SceneRdl2::scene_rdl2
        TBB::tbb
        ${PlatformSpecificLibs}
)

add_dependencies(${target} ${objLib})

# Set standard compile/link options
Moonray_cxx_compile_definitions(${target})
Moonray_cxx_compile_features(${target})
Moonray_cxx_compile_options(${target})
Moonray_link_options(${target})

if(IsDarwinPlatform)
    set_target_properties(${target} PROPERTIES LINK_FLAGS "-undefined dynamic_lookup")
endif()
# ---------------------------------------------------
# This test needs to load certain DSOs at runtime
set(dsoTargets
        CylinderLight
        DiskLight
        DistantLight
        EnvLight
        ImageMap
        MeshLight
        RectLight
        SphereLight
        SpotLight
)

# Make sure the DSOs are built when this target is built
add_dependencies(${target} ${dsoTargets})

# We need to provide the path to the DSOs this test requires at runtime.
# To enable the tests to run after building but before installing, we
# generate a list of colon-separated paths to the BINARY_DIR of each DSO.
set(pathList "")
foreach(dsoTarget ${dsoTargets})
    list(APPEND pathList $<TARGET_FILE_DIR:${dsoTarget}>)
endforeach()
if(WIN32)
    # ':' would split the drive letters there; the build copies every DSO into one folder instead
    set(rdl2DsoPath "${CMAKE_BINARY_DIR}/rdl2dso")
else()
    list(JOIN pathList ":" rdl2DsoPath)
endif()

# The final path is passed via compiler definition to the sources
target_compile_definitions(${target}
    PRIVATE
        RDL2DSO_PATH="${rdl2DsoPath}"
)
# ---------------------------------------------------

# Copy test resources from source dir to binary dir
add_custom_command(
  TARGET ${target} POST_BUILD
  COMMAND "${CMAKE_COMMAND}" -E copy
      "${CMAKE_CURRENT_SOURCE_DIR}/parking_lot-small.exr"
      "${CMAKE_CURRENT_SOURCE_DIR}/parking_lot-vsmall.exr"
      "${CMAKE_CURRENT_SOURCE_DIR}/parking_lot-vvsmall.exr"
      "$<TARGET_FILE_DIR:${target}>"
)

add_test(NAME ${target} COMMAND ${target})
set_tests_properties(${target} PROPERTIES
    LABELS "unit"
    WORKING_DIRECTORY $<TARGET_FILE_DIR:${target}>
)
