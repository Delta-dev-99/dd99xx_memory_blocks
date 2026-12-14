// SPDX-FileCopyrightText: 2022-2026 dd99
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <dd99xx/memory_blocks/block.hpp>
#include <cstddef>
#include <new>

namespace dd99xx::memory_blocks::inline dd99xx_memory_blocks_v1
{
    // Begins the lifetime of an array of `memory.size` bytes over the block, and returns the block's address
    // (null for a block without memory).
    //
    // Why: placing objects in a block is defined only where objects exist to place them into. Allocation functions
    // (`malloc`, `operator new`) implicitly create the objects a program needs in the storage they return
    // ([intro.object], C++20, P0593); memory from a block allocator comes from no allocation function, and may have held
    // other objects before. Beginning the lifetime of an array of `std::byte` is one of the operations that implicitly
    // create objects, so after this call the block holds whatever objects of implicit-lifetime types (such as an array
    // `T[n]`, whatever T is) the program's later use needs. Any objects the block held before end their lifetime.
    //
    // Use: call it once per block before creating objects in it, then create each object with `std::construct_at` or
    // placement `new`, and destroy it with `std::destroy_at`. A holder of elements (a container) indexes them through
    // the returned address cast to `T *`, without `std::launder`.
    //
    // Cost: nothing. The non-allocating placement form of array `new` adds no array overhead (CWG2382, a defect report of
    // November 2019), so the expression returns its argument, and compilers emit no code for it.
    //
    // Not usable in constant expressions: placement `new` is not, before C++26 (P2747).
    inline std::byte * begin_byte_array(const block & memory) noexcept
    {
        if (!memory.base)
            return nullptr;
        return ::new (static_cast<void *>(memory.base)) std::byte[memory.size];
    }
}
