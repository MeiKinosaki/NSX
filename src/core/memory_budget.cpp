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
  const auto percent=(reservedBytes_*100)/budgetBytes_;
  if(percent>=90)s.pressure=MemoryPressure::High;
  else if(percent>=75)s.pressure=MemoryPressure::Moderate;
 }
 return s;
}
void MemoryBudget::SetBudget(std::size_t bytes) noexcept {
 std::lock_guard<std::mutex> lock(mutex_);
 budgetBytes_=bytes;
}
} // namespace nsx::core
