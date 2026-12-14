// SPDX-FileCopyrightText: 2022-2026 dd99
// SPDX-License-Identifier: Apache-2.0

// block_formatter.hpp needs <format>, so it is hosted-only.
#include <dd99xx/memory_blocks/block_formatter.hpp>
#include <dd99xx_test/check.hpp>
#include <format>
#include <string>

int main()
{
    dd99xx::memory_blocks::block empty{};
    DD99XX_CHECK(std::format("{}", empty) == std::format("{{base={}, size=0}}", static_cast<const void *>(nullptr)));
    return DD99XX_TEST_RESULT();
}
