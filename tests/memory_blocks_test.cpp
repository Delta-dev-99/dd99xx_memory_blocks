// The memory block vocabulary on its own: it must not need the allocators (this test does not link them).
#include <dd99xx/memory_blocks/memory_blocks.hpp>
#include <dd99xx_test/check.hpp>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>

namespace mb = dd99xx::memory_blocks;

#define CHECK(...) DD99XX_CHECK(__VA_ARGS__)


// inline_block: neither copyable nor movable; aligned as requested, 1 by default; usable as a prvalue (guaranteed copy elision)
static_assert(!std::is_copy_constructible_v<mb::inline_block<16>> && !std::is_move_constructible_v<mb::inline_block<16>>);
static_assert(!std::is_copy_assignable_v<mb::inline_block<16>> && !std::is_move_assignable_v<mb::inline_block<16>>);
static_assert(alignof(mb::inline_block<3>) == 1 && sizeof(mb::inline_block<3>) == 3);
static_assert(alignof(mb::inline_block<64, 64>) == 64 && sizeof(mb::inline_block<64, 64>) == 64);
static_assert(mb::Block_Concept<mb::inline_block<8>> && mb::Block_Concept<mb::block>);
static std::size_t size_of(const mb::inline_block<32> & b) { return b.get_size(); }

// raii_block: move-only, frees on destruction
static_assert(!std::is_copy_constructible_v<mb::raii_block<>> && std::is_nothrow_move_constructible_v<mb::raii_block<>>);

// begin_byte_array: elements created after it, indexed through the cast address
struct counted
{
    static inline int alive = 0;
    int value;
    explicit counted(int v) noexcept : value(v) { ++alive; }
    ~counted() { --alive; }
};
static_assert(noexcept(mb::begin_byte_array(mb::block{})));

static int frees = 0;
static void count_free(mb::block) { ++frees; }

int main()
{
    std::byte storage[64];

    // block
    mb::block b{.base = storage, .size = 64};
    CHECK(b.get_size() == 64 && b.get_end() == storage + 64 && bool(b) && !mb::block{}.operator bool());
    CHECK(b.contains(storage) && b.contains(storage + 63) && !b.contains(storage + 64));
    CHECK(b.contains(mb::block{.base = storage + 8, .size = 8}) && !b.contains(mb::block{.base = storage + 60, .size = 8}));

    // inline_block: contains(ptr) excludes the end address, as block's does (it used to include it)
    mb::inline_block<16> ib;
    CHECK(ib.get_size() == 16 && ib.contains(ib.get_base()) && !ib.contains(ib.get_end()));
    CHECK(ib.get_block().base == ib.get_base() && ib.get_block().size == 16);
    CHECK(size_of(mb::inline_block<32>{}) == 32);

    // raii_block frees once, also after moves and release
    {
        mb::raii_block<> r{mb::block{.base = storage, .size = 8}, &count_free};
        mb::raii_block<> s = std::move(r);
        CHECK(r.empty() && !s.empty());
    }
    CHECK(frees == 1);
    {
        mb::raii_block<> r{mb::block{.base = storage, .size = 8}, &count_free};
        mb::block released = r.release();
        CHECK(released.base == storage && released.size == 8 && r.empty());
    }
    CHECK(frees == 1);
    // self-move-assignment keeps the block (it used to free it and keep the dangling block)
    {
        mb::raii_block<> r{mb::block{.base = storage, .size = 8}, &count_free};
        mb::raii_block<> & alias = r;
        r = std::move(alias);
        CHECK(!r.empty() && frees == 1);
    }
    CHECK(frees == 2);
    // move-assignment frees the block it replaces
    {
        mb::raii_block<> r{mb::block{.base = storage, .size = 8}, &count_free};
        mb::raii_block<> s{mb::block{.base = storage + 8, .size = 8}, &count_free};
        r = std::move(s);
        CHECK(frees == 3 && r.get_base() == storage + 8 && s.empty());
    }
    CHECK(frees == 4);

    // begin_byte_array returns the block's address, or null for a block without memory
    {
        alignas(counted) std::byte arena[4 * sizeof(counted)];
        mb::block memory{.base = arena, .size = sizeof arena};
        std::byte * bytes = mb::begin_byte_array(memory);
        CHECK(bytes == arena);
        CHECK(mb::begin_byte_array(mb::block{}) == nullptr);

        counted * elements = reinterpret_cast<counted *>(bytes);
        for (int i = 0; i < 4; ++i)
            std::construct_at(elements + i, i * 10);
        int sum = 0;
        for (int i = 0; i < 4; ++i)
            sum += elements[i].value;
        CHECK(sum == 60 && counted::alive == 4);
        std::destroy(elements, elements + 4);
        CHECK(counted::alive == 0);

        // the same block reused for another type, after beginning its byte array again
        int * ints = reinterpret_cast<int *>(mb::begin_byte_array(memory));
        std::construct_at(ints, 7);
        CHECK(*ints == 7);
    }

    return DD99XX_TEST_RESULT();
}
