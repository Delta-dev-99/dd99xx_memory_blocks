# Generated from DD99XX (0.11.1) by tools/export_public; do not edit here: changes are made in DD99XX.
cmake_minimum_required(VERSION 3.24)
project(
    dd99xx_memory_blocks
    VERSION 0.6.2
    HOMEPAGE_URL "https://github.com/Delta-dev-99/dd99xx_memory_blocks"
    LANGUAGES CXX
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(DD99XX_MEMORY_BLOCKS_TESTS "Build and register the tests of dd99xx_memory_blocks" ${PROJECT_IS_TOP_LEVEL})
option(DD99XX_MEMORY_BLOCKS_INSTALL "Generate the install rules of dd99xx_memory_blocks" ON)
# Dependencies: an installed package if find_package() finds one, else the public repository at the release
# tag. Declaring them first (FetchContent_Declare) in an enclosing project overrides both.
include(FetchContent)
FetchContent_Declare(
    dd99xx_assertion
    GIT_REPOSITORY https://github.com/Delta-dev-99/dd99xx_assertion.git
    GIT_TAG v0.5.3
    GIT_SHALLOW TRUE
    FIND_PACKAGE_ARGS 0.5.3 CONFIG
)
FetchContent_MakeAvailable(dd99xx_assertion)

add_library(dd99xx_memory_blocks INTERFACE)
add_library(dd99xx::memory_blocks ALIAS dd99xx_memory_blocks)
add_library(dd99xx::memory_blocks::hosted ALIAS dd99xx_memory_blocks) # the name of the same target inside DD99XX
set_target_properties(dd99xx_memory_blocks PROPERTIES EXPORT_NAME memory_blocks)
target_include_directories(
    dd99xx_memory_blocks INTERFACE "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>" "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
target_compile_features(dd99xx_memory_blocks INTERFACE cxx_std_23)
target_link_libraries(dd99xx_memory_blocks INTERFACE dd99xx::assertion)

if(DD99XX_MEMORY_BLOCKS_INSTALL)
    set(_config_dir "${CMAKE_INSTALL_LIBDIR}/cmake/dd99xx_memory_blocks")
    install(
        TARGETS dd99xx_memory_blocks
        EXPORT dd99xx_memory_blocks_targets
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    )
    install(DIRECTORY include/ DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}" FILES_MATCHING PATTERN "*.hpp")
    install(EXPORT dd99xx_memory_blocks_targets NAMESPACE dd99xx:: FILE dd99xx_memory_blocksTargets.cmake DESTINATION "${_config_dir}")
    configure_package_config_file(
        cmake/dd99xx_memory_blocksConfig.cmake.in "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_memory_blocksConfig.cmake"
        INSTALL_DESTINATION "${_config_dir}"
    )
    # 0.x releases are compatible within a minor version, later ones within a major version
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_memory_blocksConfigVersion.cmake" COMPATIBILITY SameMinorVersion ARCH_INDEPENDENT
    )
    install(
        FILES "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_memory_blocksConfig.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_memory_blocksConfigVersion.cmake"
        DESTINATION "${_config_dir}"
    )
    install(FILES LICENSE NOTICE DESTINATION "${CMAKE_INSTALL_DATADIR}/doc/dd99xx_memory_blocks")
endif()

if(DD99XX_MEMORY_BLOCKS_TESTS)
    enable_testing()
    add_library(dd99xx_memory_blocks_test_check INTERFACE)
    target_include_directories(dd99xx_memory_blocks_test_check INTERFACE test_support)

    # every header compiles on its own: one translation unit per header (fails the build, not a test)
    file(GLOB_RECURSE _headers RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/include" CONFIGURE_DEPENDS include/*.hpp)
    set(_header_checks "")
    foreach(header IN LISTS _headers)
        string(MAKE_C_IDENTIFIER "${header}" id)
        set(src "${CMAKE_CURRENT_BINARY_DIR}/header_checks/${id}.cpp")
        file(CONFIGURE OUTPUT "${src}" CONTENT "#include <${header}>\n")
        list(APPEND _header_checks "${src}")
    endforeach()
    add_library(dd99xx_memory_blocks_header_checks OBJECT ${_header_checks})
    target_link_libraries(dd99xx_memory_blocks_header_checks PRIVATE dd99xx::memory_blocks)

    foreach(
        test IN ITEMS
        tests/block_formatter_test.cpp
        tests/memory_blocks_test.cpp
        tests/versioning_test.cpp
    )
        get_filename_component(stem "${test}" NAME_WE)
        add_executable(dd99xx_memory_blocks_test--${stem} "${test}")
        target_link_libraries(dd99xx_memory_blocks_test--${stem} PRIVATE dd99xx::memory_blocks dd99xx_memory_blocks_test_check)
        add_test(NAME "memory_blocks:${stem}" COMMAND dd99xx_memory_blocks_test--${stem})
    endforeach()
endif()
