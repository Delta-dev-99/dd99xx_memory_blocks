// SPDX-FileCopyrightText: 2022-2026 dd99
// SPDX-License-Identifier: Apache-2.0

#pragma once

// AI generated
// Not included by memory_blocks.hpp: <format> is not available in freestanding implementations.

#include <dd99xx/memory_blocks/block.hpp>
#include <format>

namespace dd99xx::memory_blocks::inline dd99xx_memory_blocks_v1
{
    // (Optional) You could also add a simple formatter for std::byte*
    // if needed elsewhere, but here we directly format inside the block formatter.
}

template <>
class std::formatter<dd99xx::memory_blocks::block>
{
public:
    constexpr auto parse(std::format_parse_context& ctx)
    {
        // No format specifiers for now; just consume everything until '}'.
        auto it = ctx.begin();
        if (it != ctx.end() && *it != '}')
            throw std::format_error("invalid format args for dd99xx::memory_blocks::block");
        return it;
    }

    template <class FormatContext>
    auto format(const dd99xx::memory_blocks::block& blk, FormatContext& ctx) const
    {
        return std::format_to(ctx.out(),
                              "{{base={}, size={}}}",
                              static_cast<const void*>(blk.base),
                              blk.size);
    }
};
