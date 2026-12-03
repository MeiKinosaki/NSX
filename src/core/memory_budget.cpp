#include "memory_budget.h"
#include <algorithm>
#include <limits>

namespace nsx::core {
MemoryBudget::MemoryBudget(std::size_t budget) noexcept:budgetBytes_(budget){}
bool MemoryBudget::TryReserve(std::size_t bytes) noexcept {
 std::lock_guard<std::mutex> lock(mutex_);
 if(bytes>budgetBytes_ || reservedBytes_>budgetBytes_-bytes) return false;
 reservedBytes_+=bytes;
 peakBytes_=std::max(peakBytes_,reservedBytes_);
 return true;
}
void MemoryBudget::Release(std::size_t bytes) noexcept {
 std::lock_guard<std::mutex> lock(mutex_);
 reservedBytes_-=std::min(bytes,reservedBytes_);
}
MemoryBudgetSnapshot MemoryBudget::Snapshot() const noexcept {
 std::lock_guard<std::mutex> lock(mutex_);
 MemoryBudgetSnapshot s{budgetBytes_,reservedBytes_,peakBytes_,MemoryPressure::Normal};
 if(budgetBytes_==0 || reservedBytes_>=budgetBytes_) s.pressure=MemoryPressure::Critical;
 else {
  // Compare against rounded-up thresholds without multiplying reservedBytes_
  // by 100, which could overflow for large size_t budgets.
  const auto highThreshold=budgetBytes_-budgetBytes_/10;
  const auto moderateThreshold=budgetBytes_-budgetBytes_/4;
  if(reservedBytes_>=highThreshold)s.pressure=MemoryPressure::High;
  else if(reservedBytes_>=moderateThreshold)s.pressure=MemoryPressure::Moderate;
 }
 return s;
}
void MemoryBudget::SetBudget(std::size_t bytes) noexcept {
 std::lock_guard<std::mutex> lock(mutex_);
 budgetBytes_=bytes;
}
} // namespace nsx::core
