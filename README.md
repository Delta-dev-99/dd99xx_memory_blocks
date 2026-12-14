# dd99xx::memory_blocks — the memory block vocabulary

[![CI](https://github.com/Delta-dev-99/dd99xx_memory_blocks/actions/workflows/ci.yml/badge.svg)](https://github.com/Delta-dev-99/dd99xx_memory_blocks/actions/workflows/ci.yml)

Memory blocks are the basic unit used to represent memory: a block is a contiguous range of memory addresses. Code
that only passes memory around can use them without any allocator; the allocators of `dd99xx::allocators` are built
on them.

Some specialized block types offer RAII and other features. Their purpose is to let the user customize ownership and
lifetime responsibilities on class templates that hold memory blocks internally. Most interfaces expect the type
`block`.

## Block types

- `block`: a simple pair of pointer and size. Treat it as you would a `byte *`.
- `raii_block`: a move-only, deallocate-on-destruction block. Treat it as you would a `std::unique_ptr`.
- `inline_block<Size, Align>`: a block that contains its memory as an array member (formerly `self_contained_block`).
  `Align` defaults to 1; request the alignment the memory's user needs. Only the address of its bytes is meaningful,
  so it can be neither copied nor moved: construct it where it is used (e.g. as a prvalue at a call site) and pass its
  `get_block()` on.

### Placing objects in a block

To place objects in a block, call `begin_byte_array(blk)` once (`<dd99xx/memory_blocks/byte_array.hpp>`): it begins
the lifetime of a byte array over the block, which implicitly creates the objects later placed there (an array of
elements, say), costs nothing, and returns the block's address. Then create each object with `std::construct_at` and
destroy it with `std::destroy_at`. Memory from a block allocator comes from no allocation function, so without this
step those objects would not exist as far as the language is concerned.

### Architecture

The architecture for representing memory:

- the `block` type, the basic type used throughout;
- a system for customizing lifetime (the block concepts and the specialized block types). Specialized blocks offer
  the same interface as the plain block, but are generally not implicitly convertible to `block`; they are converted
  through a dedicated function (`get_block()`; not standardized yet).

`allocate_raii_block`, which takes an allocator, belongs to the allocators
(`<dd99xx/allocators/block_allocators/allocate_raii_block.hpp>`). `block_formatter.hpp` (a `std::formatter` for
`block`) needs `<format>`.

## Using it

Names are in namespace `dd99xx::memory_blocks` (versioned as `dd99xx_memory_blocks_v1`), headers under
`<dd99xx/memory_blocks/...>`; `<dd99xx/memory_blocks/memory_blocks.hpp>` includes them all. It needs a C++23 compiler
and standard library, and DD99XX's assertion facility, through which it checks its preconditions.

`dd99xx::memory_blocks` checks its preconditions through
[DD99XX's assertion facility](https://github.com/Delta-dev-99/dd99xx_assertion), its only dependency.

### With CMake

From the repository, at a release tag (an installed package is used instead if `find_package` finds one; the
dependency is fetched the same way):

```cmake
include(FetchContent)
FetchContent_Declare(
    dd99xx_memory_blocks
    GIT_REPOSITORY https://github.com/Delta-dev-99/dd99xx_memory_blocks.git
    GIT_TAG v0.6.2
    FIND_PACKAGE_ARGS 0.6.2 CONFIG
)
FetchContent_MakeAvailable(dd99xx_memory_blocks)

target_link_libraries(my_target PRIVATE dd99xx::memory_blocks)
```

Or install it (`cmake -B build && cmake --install build --prefix <prefix>`, which also installs the dependency it
fetched) and use `find_package(dd99xx_memory_blocks 0.6.2 CONFIG REQUIRED)`. CMake 3.24 or newer.
The assertion settings are CMake cache variables (`DD99XX_ASSERTION_PRESET`, ...).

### With Bazel

```starlark
bazel_dep(name = "dd99xx_memory_blocks", version = "0.6.2")
bazel_dep(name = "dd99xx_assertion", version = "0.5.3")  # to set its build flags

# until the modules are in a registry
git_override(
    module_name = "dd99xx_memory_blocks",
    remote = "https://github.com/Delta-dev-99/dd99xx_memory_blocks.git",
    tag = "v0.6.2",
)
git_override(
    module_name = "dd99xx_assertion",
    remote = "https://github.com/Delta-dev-99/dd99xx_assertion.git",
    tag = "v0.5.3",
)
```

and depend on `@dd99xx_memory_blocks//:memory_blocks`. Bazel 9; build with `--cxxopt=-std=c++23`. The assertion
settings are build flags (`--@dd99xx_assertion//:preset=hardened`, ...), which a module can only name if it depends on
`dd99xx_assertion` directly, hence the second `bazel_dep`.

### Releases

Versions follow SemVer. Before 1.0, the API and ABI may change between minor versions; the names stay in the
`dd99xx_memory_blocks_v1` namespace until 1.0, which will move them to `dd99xx_memory_blocks_v1_1`, so that code built
against a 0.x release does not link with 1.0.

This repository is generated from DD99XX, where the component is developed: issues are welcome here, and pull
requests are ported there.

## License

Licensed under the Apache License, Version 2.0 (`LICENSE`, `NOTICE`).
