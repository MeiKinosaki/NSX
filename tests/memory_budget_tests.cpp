#include "memory_budget.h"
#include <cassert>
#include <cstddef>
int main(){
 nsx::core::MemoryBudget budget(1024);
 assert(budget.TryReserve(512));
 assert(budget.Snapshot().reservedBytes==512);
 assert(budget.TryReserve(256));
 assert(budget.Snapshot().pressure==nsx::core::MemoryPressure::Moderate);
 assert(!budget.TryReserve(300));
 budget.Release(256);
 assert(budget.Snapshot().reservedBytes==512);
 assert(budget.Snapshot().peakBytes==768);
 budget.Release(2048);
 assert(budget.Snapshot().reservedBytes==0);
 return 0;
}
