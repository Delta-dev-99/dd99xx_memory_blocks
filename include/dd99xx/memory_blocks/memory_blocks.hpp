#pragma once
// FILE: "dd99xx/memory_blocks/memory_blocks.hpp"

// The memory block vocabulary: `block`, `raii_block`, `inline_block`, the block concepts, and `begin_byte_array`.
// block_formatter.hpp (a std::formatter for block) is not included here: <format> is not freestanding.
#include <dd99xx/memory_blocks/block.hpp>
#include <dd99xx/memory_blocks/block_concept.hpp>
#include <dd99xx/memory_blocks/byte_array.hpp>
#include <dd99xx/memory_blocks/inline_block.hpp>
#include <dd99xx/memory_blocks/raii_block.hpp>
