// SPDX-FileCopyrightText: 2022-2026 dd99
// SPDX-License-Identifier: Apache-2.0

#pragma once
// The memory blocks assert through DD99XX's assertion facility (dd99xx/assertion/assertion.hpp), so they are
// configured, and their failures handled, like every other component's. A failure names the component
// `memory_blocks` (assertion_info::component).
#include <dd99xx/assertion/assertion.hpp>

// DD99XX_MEMORY_BLOCKS_ASSERT(kind, severity, message, condition)
#define DD99XX_MEMORY_BLOCKS_ASSERT(...) DD99XX_ASSERT(memory_blocks, __VA_ARGS__)
