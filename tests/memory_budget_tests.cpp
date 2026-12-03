#include "memory_budget.h"
#include <cassert>
#include <cstddef>
#include <limits>

int main() {
    using nsx::core::MemoryBudget;
    using nsx::core::MemoryPressure;

    MemoryBudget budget(1024);
    assert(budget.TryReserve(512));
    assert(budget.Snapshot().reservedBytes == 512);
    assert(budget.TryReserve(256));
    assert(budget.Snapshot().pressure == MemoryPressure::Moderate);
    assert(!budget.TryReserve(300));
    budget.Release(256);
    assert(budget.Snapshot().reservedBytes == 512);
    assert(budget.Snapshot().peakBytes == 768);
    budget.Release(2048);
    assert(budget.Snapshot().reservedBytes == 0);
    assert(budget.Snapshot().pressure == MemoryPressure::Normal);

    // Exercise the exact boundaries used by the pressure classifier.
    MemoryBudget thresholds(1000);
    assert(thresholds.TryReserve(749));
    assert(thresholds.Snapshot().pressure == MemoryPressure::Normal);
    assert(thresholds.TryReserve(1));
    assert(thresholds.Snapshot().pressure == MemoryPressure::Moderate);
    assert(thresholds.TryReserve(150));
    assert(thresholds.Snapshot().pressure == MemoryPressure::High);
    thresholds.Release(100);
    assert(thresholds.Snapshot().pressure == MemoryPressure::Moderate);

    // Large budgets must not overflow while calculating 75%/90% thresholds.
    MemoryBudget large(std::numeric_limits<std::size_t>::max());
    const auto high = std::numeric_limits<std::size_t>::max()
                    - std::numeric_limits<std::size_t>::max() / 10;
    assert(large.TryReserve(high - 1));
    assert(large.Snapshot().pressure == MemoryPressure::Moderate);
    assert(large.TryReserve(1));
    assert(large.Snapshot().pressure == MemoryPressure::High);

    MemoryBudget zero(0);
    assert(zero.Snapshot().pressure == MemoryPressure::Critical);
    assert(!zero.TryReserve(1));
    return 0;
}
