#pragma once
#include <cstddef>
#include <cstdint>
#include <mutex>

namespace nsx::core {
enum class MemoryPressure { Normal, Moderate, High, Critical };
struct MemoryBudgetSnapshot {
 std::size_t budgetBytes=0, reservedBytes=0, peakBytes=0;
 MemoryPressure pressure=MemoryPressure::Normal;
};
// Tracks NSX-owned reservations; it does not measure or control all system RAM.
class MemoryBudget {
public:
 explicit MemoryBudget(std::size_t budgetBytes) noexcept;
 bool TryReserve(std::size_t bytes) noexcept;
 void Release(std::size_t bytes) noexcept;
 MemoryBudgetSnapshot Snapshot() const noexcept;
 void SetBudget(std::size_t bytes) noexcept;
private:
 mutable std::mutex mutex_;
 std::size_t budgetBytes_=0, reservedBytes_=0, peakBytes_=0;
};
} // namespace nsx::core
