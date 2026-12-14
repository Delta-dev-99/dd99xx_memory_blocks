// SPDX-FileCopyrightText: 2022-2026 dd99
// SPDX-License-Identifier: Apache-2.0

// Every name of the component is declared in its version namespace (dd99xx_memory_blocks_v1).
#include <dd99xx/memory_blocks/memory_blocks.hpp>
#include <dd99xx_test/check.hpp>

// dd99xx/memory_blocks/block.hpp
using dd99xx::memory_blocks::dd99xx_memory_blocks_v1::block;
// dd99xx/memory_blocks/block_concept.hpp
using dd99xx::memory_blocks::dd99xx_memory_blocks_v1::Block_Concept;
using dd99xx::memory_blocks::dd99xx_memory_blocks_v1::Movable_Block;
// dd99xx/memory_blocks/inline_block.hpp
using dd99xx::memory_blocks::dd99xx_memory_blocks_v1::inline_block;
// dd99xx/memory_blocks/raii_block.hpp
using dd99xx::memory_blocks::dd99xx_memory_blocks_v1::raii_block;

int main() { return DD99XX_TEST_RESULT(); }
