#include "arm64_memory.h"

#include <cassert>
#include <cstdint>
#include <limits>
#include <new>
#include "memory_budget.h"

int main() {
    nsx::memory::Arm64Memory memory(32);
    assert(memory.Size() == 32);

    assert(memory.Write8(0, 0xA5));
    assert(memory.Write16(1, 0xB6C7));
    assert(memory.Write32(4, 0x12345678u));
    assert(memory.Write64(8, 0x0123456789ABCDEFull));

    std::uint8_t value8 = 0;
    std::uint16_t value16 = 0;
    std::uint32_t value32 = 0;
    std::uint64_t value64 = 0;
    assert(memory.Read8(0, value8) && value8 == 0xA5);
    assert(memory.Read16(1, value16) && value16 == 0xB6C7);
    assert(memory.Read32(4, value32) && value32 == 0x12345678u);
    assert(memory.Read64(8, value64) && value64 == 0x0123456789ABCDEFull);

    // Out-of-range operations fail and do not alter the output value.
    value32 = 0xDEADBEEFu;
    assert(!memory.Read32(30, value32));
    assert(value32 == 0xDEADBEEFu);
    assert(!memory.Write64(28, 0));
    assert(!memory.Read8(std::numeric_limits<std::uint64_t>::max(), value8));
    assert(!memory.Write8(32, 0));
    nsx::core::MemoryBudget budget(64);
    {
        nsx::memory::Arm64Memory budgeted(48, &budget);
        assert(budget.Snapshot().reservedBytes == 48);
        bool rejected = false;
        try { nsx::memory::Arm64Memory tooLarge(32, &budget); }
        catch (const std::bad_alloc&) { rejected = true; }
        assert(rejected);
    }
    assert(budget.Snapshot().reservedBytes == 0);
    return 0;
}
