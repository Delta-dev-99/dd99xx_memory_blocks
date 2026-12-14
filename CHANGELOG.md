# Changelog of dd99xx_memory_blocks

One section per release, newest first. Versions follow Semantic Versioning: before 1.0, a minor version may
break the API and the ABI. Each release is also a tag `vX.Y.Z` of this repository.

## 0.6.2

- the mirrors' CI runs once per release, not twice
- NOTICE files name the right years and drop the self-attribution line
- SPDX tags in every C++ file of the published components
- CONTRIBUTING, SECURITY, CODE_OF_CONDUCT and CHANGELOG in every public repository
- each public README shows its repository's CI status badge
- requires dd99xx_assertion 0.5.3

## 0.6.1

- block::get_base, get_size, get_end and contains are [[nodiscard,
  gnu::pure]]: Clang can use assertions on them as assumptions when
  assertions are not enforced. Discarding their result now warns.
- requires dd99xx_assertion 0.5.2.

## 0.6.0

Breaking: self-move-assignment of raii_block (b = std::move(b)) is a
precondition violation, checked through dd99xx_assertion (argument_domain,
high) instead of being tolerated. Like every check, it costs nothing when
assertions are not enforced.
The library now depends on dd99xx_assertion (0.5.1), fetched or found like
any dependency; its settings and failure handler apply to memory_blocks too.

## 0.5.0

First release of the memory blocks on their own, formerly part of the
allocators repository: block, raii_block, inline_block and begin_byte_array,
in dd99xx::memory_blocks; a CMake package and a Bazel module.
